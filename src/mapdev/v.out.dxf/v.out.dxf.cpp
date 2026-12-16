/*      vect.to.dxf PATH FILENAME DXF_FILENAME
        will convert vector files into autocad files.  This program is
        a small demo and not to be taken seriously.                     

**      written by Chuck Ehlschlaeger                                   
**      improved March 15, 1989:  take it a little more seriously, but
        not too much.                                                   
**      at this stage of the game, this program will combine a vector
	file and an attribute file into a dxf file.  The layer names
   	(AV_..., LV_..., AC_..., LC_... will be based on the filename in 
	the ascii and att subdirectories.                               

**      PATH is parent directory location for the directories /dig_ascii
	and /dig_att which will contain the file FILENAME.  DXF_FILENAME
	is the path and filename of the resulting dxf file.             

**      Revised for Grass4.0- converted for new command parser 1/91 -dks
**         BUT--still needs to be set up for binary input before
	   moved from alpha to main installation.

**      revised usage:

	   v.out.dxf input=filename (ascii and att)  output=[path/]dfxfilename 
**/

#include <string.h>
#include <stdlib.h>
#include <string>
#include "gis.h"
#include "Vect.h"
#include "dig_atts.h"
#include "to.dxf.h"
#include "local_proto.h"

/* convert meters to inches						*/
#define MULTIPLY 	1 /* inches to meters 3.281 * 12.0 */
/* size of text compared to screen=1					*/
#define TEXT_SIZE	.003
#define CENTERED	4

FILE	*fpvect; /* file pointer to vector (asciir) file                  */
FILE    *fpcatt;   	/* file pointer to attribute file               */
char    layer[80];	/* char string of shortened vector file name    */
char	lv_layer[33];
char	av_layer[33];
char	ac_layer[33];
char	lc_layer[33];

int 
main (int argc, char *argv[])
{
	double textsize;
	struct Option *old, *output;
	char *mapset, *dig_name, *dxf_name;
	char any_mapset[] = "";
	struct GModule *module;

	G_gisinit (argv[0]);
	
	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Exports GRASS vector files to DXF file format.";

    old = G_define_option();
    old->key			= "input";
    old->type			= TYPE_STRING;
    old->required		= YES;
    old->multiple		= NO;
    old->gisprompt		= "old,dig_ascii,dig_ascii";
    old->description		= "vector ascii input file";
    
    output = G_define_option();
    output->key			= "output";
    output->type			= TYPE_STRING;
    output->required		= YES;
    output->multiple		= NO;
    output->description		= "dxf output file";


        if (G_parser (argc, argv))
    	exit (-1);
    
        dig_name = old->answer;
        dxf_name = output->answer;
    
        if (!*dig_name  || !*dxf_name )
        {
            fprintf (stderr, "%s: Command line error: missing input or output name.\n\n", argv[0]);
    	G_usage();
            exit (-1);
        }
    
        if ((mapset = G_find_file2("dig_ascii", dig_name, any_mapset)) == NULL)
        {
        G_fatal_error("Could not find Vector Ascii file <%s>\n", dig_name);
        }
    
        if (!G_find_file2("dig_att", dig_name, mapset))
        {
        G_fatal_error("Could not find Vector Attribute file <%s>\n", dig_name);
        }
    
        if((fpvect = G_fopen_old("dig_ascii", dig_name, mapset)) == NULL)      {
    	    fprintf(stderr,"ERROR, vector file name:%s cannot be opened\n",
    			    dig_name);
    	    exit(-1);
        }
    
        if((fpcatt = G_fopen_old("dig_att", dig_name, mapset)) == NULL)        {
    	    fprintf(stderr,"ERROR, attribute file:%s cannot be opened\n",
    			    dig_name);
    	    exit(-1);
        }
    
        dxf_open(dxf_name);
    

#ifdef OLD	
	if(argc != 4)   {
		fprintf(stderr,"ERROR, command line format is:\n");	
		fprintf(stderr,"vect.to.dxf PATH FILENAME");
		fprintf(stderr," DXF_FILENAME\n");
		exit(1);
	}
	init_vars(argv);          /* sets file pointers                  */
#endif /*OLD*/

	textsize = do_limits();   /*does header in fpdxf                 */
	make_layername(dig_name);  /* replaces . with _ in layername      */
	dxf_entities();
	if (add_plines() != 0)    /* puts plines in fpdxf                */
		G_fatal_error("Cannot read complete vector input <%s>", dig_name);
	add_text(textsize);       /*puts categories as text in fpdxf     */
	dxf_endsec();
	if (do_eof() != 0)        /* puts final stuff in fpdxf, closes file */
		G_fatal_error("Cannot finish DXF output <%s>", dxf_name);
	return EXIT_SUCCESS;
}



#ifdef OLD 

int 
init_vars (char *argv[]) 
{ 
	char *ascii = "/dig_ascii/";
	char *att = "/dig_att/";
	char dig_ascii[120];
	char dig_att[120];
	char name[40];

	strcpy(dig_att, *++argv);  /*argv[1]*/
	strcpy(dig_ascii, *argv);  /*argv[1]*/
	strcpy(name, *++argv);     /*argv[2]*/
	strcat(dig_att, att);
	strcat(dig_ascii, ascii);
	strcat(dig_att, name);
	strcat(dig_ascii, name);
	/*DEBUG*/ fprintf (stderr, "dig_att '%s', dig_ascii '%s', name '%s'\n", dig_att, dig_ascii, name);
	exit(-1);
 	if((fpvect = fopen(dig_ascii, "r")) == NULL)      {
		fprintf(stderr,"ERROR, vector file name:%s cannot be opened\n",
				dig_ascii);
		exit(1);
	}
	if((fpcatt = fopen(dig_att, "r")) == NULL)        {
		fprintf(stderr,"ERROR, attribute file:%s cannot be opened\n",
				dig_att);
		exit(1);
	}
	*++argv;
	dxf_open(*argv);
}
#endif /*OLD*/

double do_limits (void)
{
    struct dig_head head = {};
    if (dig_read_head_ascii(fpvect, &head) != 0)
        G_fatal_error("Cannot read vector ASCII header");

    const double west = head.W * MULTIPLY, east = head.E * MULTIPLY;
    const double south = head.S * MULTIPLY, north = head.N * MULTIPLY;
    double textsize;

	dxf_header();
	dxf_limits(north,south,east,west);
	dxf_endsec();

	if((east - west) >= (north - south))
		textsize = (east - west) * TEXT_SIZE;
	else	textsize = (north - south) * TEXT_SIZE;
	return(textsize);
}


int make_layername (const char *filename)
{
    const char *base = strrchr(filename, '/');
    base = base ? base + 1 : filename;
    const char *qualifier = strchr(base, '@');
    size_t count = qualifier ? static_cast<size_t>(qualifier - base) : strlen(base);
    if (count > sizeof(lv_layer) - 4)
        count = sizeof(lv_layer) - 4;

    for (size_t index = 0; index < count; ++index) {
        const unsigned char c = static_cast<unsigned char>(base[index]);
        layer[3 + index] = c == '.' ? '_' : static_cast<char>(toupper(c));
    }
    layer[3 + count] = '\0';

	dxf_tables();
	dxf_linetype_table(1);
	dxf_solidline();
	dxf_endtable();
	dxf_layer_table(5);
	dxf_layer0();

	layer[0] = 'A';
	layer[1] = 'V';
	layer[2] = '_';
	strcpy(av_layer,layer);
	dxf_layer(layer,1,"CONTINUOUS",0);
	layer[0] = 'L';
	strcpy(lv_layer,layer);
	dxf_layer(lv_layer,2,"CONTINUOUS",0);
	layer[1] = 'C';
	strcpy(lc_layer,layer);
	dxf_layer(lc_layer,3,"CONTINUOUS",0);
	layer[0] = 'A';
	strcpy(ac_layer,layer);
	dxf_layer(ac_layer,4,"CONTINUOUS",0);

	dxf_endtable();
	dxf_endsec();

	return 0;
}

int 
add_plines (void)
{
    char type;
    while (fscanf(fpvect, " %c", &type) == 1) {
        if (type == 'E' || type == 'e')
            break;
        int vertices;
        if (fscanf(fpvect, "%d", &vertices) != 1 || vertices < 0)
            G_fatal_error("Error reading number of vector vertices");

        const char *name = type == 'A' ? av_layer : lv_layer;
        const bool export_line = type == 'A' || type == 'L';
        if (export_line)
            dxf_polyline(name);
        for (int vertex = 0; vertex < vertices; ++vertex) {
            double x, y;
            if (fscanf(fpvect, "%lf %lf", &y, &x) != 2)
                G_fatal_error("Error reading vector coordinates");
            if (export_line)
                dxf_vertex(name, x * MULTIPLY, y * MULTIPLY, 0.);
        }
        if (export_line)
            dxf_poly_end(name);
        /*DEBUG*//*	fprintf (stdout,"p");*/
    }
    return ferror(fpvect) ? -1 : 0;
}

int 
add_text (double textsize)
{
    struct attribute point;
    int status;
    while ((status = read_att_struct(fpcatt, &point)) == 0) {
        const char type = ATT_TYPES[static_cast<unsigned char>(point.type)];
        if (type != 'A' && type != 'L')
            continue;
        const std::string category = std::to_string(point.cat);
        const char *name = type == 'A' ? ac_layer : lc_layer;
        dxf_text(name, point.x * MULTIPLY, point.y * MULTIPLY, 0., textsize,
                 CENTERED, category.c_str());
        /*DEBUG*//*fprintf (stdout,"t");*/
    }
    if (status < 0)
        G_fatal_error("Error reading vector attributes");
    return 0;
}

int 
do_eof (void)
{
	fclose(fpvect);
	fclose(fpcatt);
	return dxf_eof();
}
