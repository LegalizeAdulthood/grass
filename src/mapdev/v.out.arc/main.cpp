/* 
 *$Id$
 *
 * Vexport_arc.c 1.0   04/90
**  Written by  Dave Johnson
**  DBA Systems, Inc.
**
**  modified by R.L.Glenn
**  USDA, Soil COnservation Service, CGIS Staff
**
**  modified by David Stigberg
**  USA-CERL
*/

#define MAIN
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include "gis.h"
#include "Vect.h"
#include "v_out_arc.h"
#include "gtoa.h"

#define  USAGE  "v.out.arc vect=name type=name arc_prefix=name [separator=name]\n"


#define POLY_TYPE        1
#define LINE_TYPE        0

/*  command line args */
static	char  *cov_type = NULL ;
static	char  *dig_name = NULL ;
static	char  *arc_prefix = NULL ;

#ifdef OLDPARSE
static  int  load_args() ;

#endif /*OLDPARSE*/

int 
main (int argc, char **argv)
{
	const char *progname;
	/*struct dig_head head;*/
	struct Map_info Map;
	int	done=0, ret, coverage;
	int level;
	char *mapset;


	FILE	*pol_file,
		*lin_file,
		*lab_file,
		*txt_file;

	struct Option *opt1, *opt2, *opt3, *opt4;
	struct GModule *module;

	G_gisinit(argv[0]);
	
	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Exports GRASS vector files to ARC/INFO's 'ungenerate' file format.";

	/* Define the different options */

	opt1 = G_define_option() ;
	opt1->key        = "vect";
	opt1->type       = TYPE_STRING;
	opt1->required   = YES;
	opt1->description= "input vector file for ARC/INFO conversion";
	opt1->gisprompt  ="old,dig,vector";

	opt2 = G_define_option() ;
	opt2->key         = "type";
	opt2->type        = TYPE_STRING;
	opt2->options     = "polygon,line";
	opt2->required    = YES;
	opt2->description = "coverage type";

	opt3 = G_define_option() ;
	opt3->key        = "arc_prefix";
	opt3->type       = TYPE_STRING;
	opt3->required   = YES;
	opt3->description= "prefix for ARC/INFO output filenames";

	opt4 = G_define_option() ;
	opt4->key        = "separator";
	opt4->type       = TYPE_STRING;
	opt4->required   = NO;
	opt4->description= "field separator";
	opt4->answer     = "space";

	if (G_parser (argc, argv))
		exit (-1);

	progname = G_program_name();

	/*global flags, zero until respective files are actually written to*/
	pol_flg = 0; /*apparent BUG--.pol suffix never implemented*/
	lin_flg = 0;
	lab_flg = 0;
	txt_flg = 0;

	/*set coverage: polygon vs. line*/

	if (strcmp (opt2->answer, "polygon") == 0)
			coverage = POLY_TYPE;
	else
	{
		if (strcmp (opt2->answer, "line") == 0)
			coverage = LINE_TYPE;
		else
		{
			G_fatal_error("%100s: Must specify POLYGON or LINE coverage type.\n",
					progname);
		}
    }

	fprintf(stderr, "%s: Coverage type = %s\n", progname, coverage ? "polygon":"line");

	dig_name = opt1->answer;
	arc_prefix = opt3->answer;

	/*verify that required filenames are there*/
	if (!*dig_name  || !*arc_prefix)
	{
		fprintf (stderr, "\n\n%s: Command line error: missing vector input name or ARC/INFO prefix.\n\n", progname);
		G_usage();
		exit (-1);
	}
	if ((opt4->answer == NULL)||(strcmp(opt4->answer, "space")==0))
	{
	   separator = ' ';
	   space = 1;
	}
	else 
	{
	   if (strlen(opt4->answer) != 1)
	       G_fatal_error("A separator field must consist of one character only!");
	   else      separator = *(opt4->answer);
        }

	char mapset_search[] = "";
	if ((mapset = G_find_vector2 (dig_name, mapset_search)) == NULL)
	{
		G_fatal_error("Could not find vector file <%s>\n", dig_name);
	}


/* Do initial read of DIGIT file */
    fprintf (stdout,"\nLoading vector information.\n");


    level = Vect_open_old (&Map, dig_name, mapset);

    if (level < 2)
        G_fatal_error ("You must run v.support before running this program");

#ifdef OLD_LIB
	dig_P_init(dig_name,mapset,&Map);

	if (!Map.all_areas || !Map.all_isles)
	{
		G_fatal_error("You must first run v.support on this data.\n");
		exit(-1);
	}
#endif /*OLD_LIB*/

	/* Polygon arcs use .pol and line coverage uses .lin. */
	const std::string prefix(arc_prefix);
	const std::string lin_filename = prefix +
		(coverage == POLY_TYPE ? ".pol" : ".lin");
	const std::string lab_filename = prefix + ".lab";
	const std::string txt_filename = prefix + ".txt";

	if ((lin_file = fopen(lin_filename.c_str(), "w")) == nullptr)
		G_fatal_error("Cannot open ARC/INFO lines file <%s>", lin_filename.c_str());
	if ((lab_file = fopen(lab_filename.c_str(), "w")) == nullptr)
		G_fatal_error("Cannot open ARC/INFO label-points file <%s>", lab_filename.c_str());
	if ((txt_file = fopen(txt_filename.c_str(), "w")) == nullptr)
		G_fatal_error("Cannot open ARC/INFO label-text file <%s>", txt_filename.c_str());

	if (coverage == POLY_TYPE)
	{
		fprintf (stdout,"ARC Area/Polygon data being created\n");
		write_areas(dig_name,mapset,&Map,lin_file,lab_file,txt_file);
		/*dig_P_fini(&Map);*/
		/*
		G_file_name(dig_filepath,"dig",dig_name,mapset);
		dig_fp = fopen(dig_filepath,"r");
		*/
        /*
		dig_read_head_binary(Map.digit,&head);
		*/
		write_area_lines(&Map, lin_file);
		lin_flg=1;
	}
	else
	{
		fprintf (stdout,"ARC Line data being created\n");
		write_lines(dig_name,mapset,&Map,lin_file,txt_file);
	}
	Vect_close (&Map);

	const bool line_ok = fclose(lin_file) == 0;
	const bool label_ok = fclose(lab_file) == 0;
	const bool text_ok = fclose(txt_file) == 0;
	if (!line_ok || !label_ok || !text_ok)
		G_fatal_error("Could not write ARC/INFO coverage <%s>", arc_prefix);

	/* delete new files not written to */

	if (!lin_flg)
	{
		remove(lin_filename.c_str());
	}
	if (!lab_flg)
	{
		remove(lab_filename.c_str());
	}
	if (!txt_flg)
	{
		remove(txt_filename.c_str());
	}

	exit(0);
}

#ifdef OLD_PARSER
static 
load_args (int position, char *str)
{
	    switch(position)
	    {
	case 1:
		if (strcmp(str,"area")==0) cov_type = G_store("polygon") ;
		    if (strcmp(str,"line")==0) cov_type = G_store("line") ;
		    break ;
	    case 2:
		dig_name = G_store(str) ;
		    break ;
	    case 3:
		arc_name = G_store(str) ;
		    break ;
	    default:
		break;
	}	/*  switch  */

	return (0);
}
#endif /*OLD_PARSER*/

