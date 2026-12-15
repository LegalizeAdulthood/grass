#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "local_proto.h"

const float GS_BLANK=1.70141E+038;

int 
main (int argc, char *argv[])
{
	char *input;
	char *output;
	char *title;
	char *temp;
	char err[64];
	char tmp[1024];
	FILE *fd, *ft;
	char *stdin_copy = NULL;
	int cf,direction,sz;
	struct Cell_head cellhd;
	void *rast, *rast_ptr;
	int row, col;
	int nrows, ncols;
	double x;
	char y[128];
	struct GModule *module;
	struct
	{
		struct Option *input, *output, *title, *mult, *nv;
	} parm;
	struct
	{
		struct Flag *i, *f, *d, *s;
	} flag;
	char *null_val_str;
	DCELL mult;
	RASTER_MAP_TYPE data_type;

	G_gisinit (argv[0]);

	module = G_define_module();
	static char module_description[] = "Convert an ASCII raster text file into a (binary) raster map layer.";
	module->description = module_description;

	parm.input = G_define_option();
	static char input_key[] = "input";
	parm.input->key = input_key;
	parm.input->type = TYPE_STRING;
	parm.input->required = YES;
	static char input_description[] = "Ascii raster file to be imported";
	parm.input->description = input_description;
	static char input_gisprompt[] = "file,file,file";
	parm.input->gisprompt = input_gisprompt;

	parm.output = G_define_option();
	static char output_key[] = "output";
	parm.output->key = output_key;
	parm.output->type = TYPE_STRING;
	parm.output->required = YES;
	static char output_description[] = "Name for resultant raster map";
	parm.output->description = output_description;
	static char output_gisprompt[] = "any,cell,raster";
	parm.output->gisprompt = output_gisprompt;

	parm.title = G_define_option();
	static char title_key[] = "title";
	parm.title->key = title_key;
	static char title_key_desc[] = "\"phrase\"";
	parm.title->key_desc = title_key_desc;
	parm.title->type = TYPE_STRING;
	parm.title->required = NO;
	static char title_description[] = "Title for resultant raster map";
	parm.title->description = title_description;

	parm.mult = G_define_option();
	static char mult_key[] = "mult";
	parm.mult->key = mult_key;
	parm.mult->type = TYPE_DOUBLE;
	static char mult_answer[] = "1.0 or read from header";
	parm.mult->answer = mult_answer;
	parm.mult->required = NO;
	static char mult_description[] = "Multiplier for ascii data";
	parm.mult->description = mult_description;

        parm.nv = G_define_option();
        static char nv_key[] = "nv";
        parm.nv->key = nv_key;
        parm.nv->type = TYPE_STRING;
        parm.nv->required = NO;
        parm.nv->multiple = NO;
	static char nv_answer[] = "* or read from header";
	parm.nv->answer = nv_answer;
        static char nv_description[] = "String representing NULL value data cell";
        parm.nv->description = nv_description;

	flag.i = G_define_flag();
	flag.i->key = 'i';
	static char i_description[] = "integer values are imported";
	flag.i->description = i_description;

	flag.f = G_define_flag();
	flag.f->key = 'f';
	static char f_description[] = "floating point values are imported";
	flag.f->description = f_description;

	flag.d = G_define_flag();
	flag.d->key = 'd';
	static char d_description[] = "double floating point values are imported";
	flag.d->description = d_description;


	flag.s = G_define_flag();
	flag.s->key = 's';
	static char s_description[] = "SURFER (Golden Software) ascii grid file will be imported";
	flag.s->description = s_description;

	if (G_parser(argc,argv))
		exit(1);
	input = parm.input->answer;
	output = parm.output->answer;

	temp = G_tempfile();
	ft=fopen(temp,"w+b");
	if(ft==NULL)
	{
		perror("temporary file");
		exit(-1);
	}

	title = parm.title->answer;
	if (title)
		G_strip (title);
        if(strcmp(parm.mult->answer, "1.0 or read from header")==0)
	    G_set_d_null_value(&mult, 1);
        else
	   if ((sscanf(parm.mult->answer,"%lf",&mult)) != 1) 
	   {
	      sprintf(tmp, "wrong entry for multiplier: %s", parm.mult->answer);
	      G_usage();
	      exit(-1) ;
           }
	if(strcmp(parm.nv->answer, "* or read from header")==0)
	   null_val_str = NULL;
        else
	   null_val_str = parm.nv->answer;

        data_type = -1;
	if (flag.i->answer) {		/* interger data */
	  data_type = CELL_TYPE;
	}
	if (flag.f->answer) {		/* floating-point data */
	  data_type = FCELL_TYPE;
	}
	if (flag.d->answer) {		/* double data; overwrite others */
	  data_type = DCELL_TYPE;
	} 

	if (strcmp ("-", input) == 0)
	{
		stdin_copy = G_tempfile();
		fd = fopen(stdin_copy, "w+");
		if (fd == NULL)
			perror(stdin_copy), exit(1);
		if (file_cpy(stdin, fd) < 0)
		{
			fclose(fd);
			remove(stdin_copy);
			exit(1);
		}
	}
	else
		fd = fopen(input, "r");

	if (fd == NULL)
	{
		perror(input);
		G_usage();
		exit(-1) ;
	}

	direction=1;
        sz=0;
	if(flag.s->answer)
        {
		sz=getgrdhead(fd, &cellhd);
                /* for Surfer files, the data type is always FCELL_TYPE,
                   the multiplier and the null_val_str are never used */
		data_type=FCELL_TYPE;
		mult=1.;
		static char empty_null_value[] = "";
		null_val_str=empty_null_value;
		/* rows in surfer files are ordered from bottom to top,
		   opposite of normal GRASS ordering */
		direction=-1;
        }
	else sz=gethead(fd, &cellhd, &data_type, &mult, &null_val_str);

	if(!sz)
	{
		fprintf (stderr, "Can't proceed\n");
		exit(1);
	}

	nrows = cellhd.rows;
	ncols = cellhd.cols;
	if(G_set_window(&cellhd) < 0)
		exit(3);

	if (nrows != G_window_rows())
	{
		fprintf (stderr,
		  "OOPS: rows changed from %d to %d\n", nrows, G_window_rows());
		exit(1);
	}
	if (ncols != G_window_cols())
	{
		fprintf (stderr,
		  "OOPS: cols changed from %d to %d\n", ncols, G_window_cols());
		exit(1);
	}


	rast_ptr=G_allocate_raster_buf(data_type);
	rast = rast_ptr;
	if (G_legal_filename(output) < 0) {
	  sprintf(err, "%s -- illegal output file name", output);
	  G_fatal_error("%s", err);
	  exit(1);
	}
	cf = G_open_raster_new(output, data_type);
	if (cf < 0)
	{
		char msg[100];
		sprintf (msg, "unable to create raster map %s", output);
		G_fatal_error("%s", msg);
		exit(1);
	}
	for (row = 0; row < nrows; row++)
	{
		G_percent(row, nrows, 2);
		for (col = 0; col < ncols; col++)
		{
			if (fscanf (fd, "%127s", y) != 1)
			{
				char msg[100];
				G_unopen_cell (cf);
				sprintf (msg,
				  "data conversion failed at row %d, col %d\n",
				   row+1, col+1);
				G_fatal_error("%s", msg);
				exit(1);
			}
			if (strcmp(y, null_val_str)) {
			  x = atof(y);
			  if((float)x==GS_BLANK)
			  {
			    G_set_null_value(rast_ptr, 1, data_type);
			  }
			  else
			  {
			    G_set_raster_value_d(rast_ptr,
				(DCELL)(x * mult), data_type);
			  }
			}
			else {
			   G_set_null_value(rast_ptr, 1, data_type);
			}
			rast_ptr = G_incr_void_ptr(rast_ptr,
					G_raster_size(data_type));
		}
		fwrite(rast,G_raster_size(data_type),ncols,ft);
		rast_ptr = rast;
	}
	G_percent(nrows, nrows, 2);
	fprintf (stderr, "CREATING SUPPORT FILES FOR %s\n", output);

	sz=0;
	if(direction<0)
	{
		sz=-ncols*G_raster_size(data_type);
		fseek(ft,sz,SEEK_END);
		sz*=2;	
	}
	else
	{
		fseek(ft,0,SEEK_SET);
	}
	for (row=0; row< nrows; row+=1)
	{
		fread(rast, G_raster_size(data_type),ncols,ft);
		G_put_raster_row (cf, rast, data_type);
		fseek(ft,sz,SEEK_CUR);
        }
	fclose(ft);
	remove(temp);
	fclose(fd);
	if (stdin_copy)
		remove(stdin_copy);

	G_close_cell (cf);
	if (title)
		G_put_cell_title (output, title);
	exit (0);
}

int 
file_cpy (FILE *from, FILE *to)
{
	char buf[BUFSIZ];
	long size;
	int  written = 0;

	while (1)
	{
		size = fread (buf, 1, BUFSIZ, from);
		if (!size)
		{
			if (written)
			{
				fflush (to);
				fseek (to, 0l, 0);
			}
			return (0);
		}
		if (!fwrite (buf, 1, size, to))
		{
			perror ("file copy");
			return (-1);
		}
		written = 1;
	}
	/* NOTREACHED */
}
