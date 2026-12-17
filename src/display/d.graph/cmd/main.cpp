/*
 *   d.graph
 *
 *   Draw graphics in a graphics window.   Graph lines come from stdin,
 *      unless input specified.
 *
 */

#define MAIN
#include <stdio.h>
#include <stdlib.h>
#include "gis.h"
#include "display.h"
#include "raster.h"
#include "options.h"
#include "local_proto.h"

int main (int argc, char **argv)
{
	char window_name[64] ;
	struct GModule *module;
	struct Option *opt1, *opt2 ;

	/* Initialize the GIS calls */
	G_gisinit(argv[0]) ;

	module = G_define_module();
	static char module_description[] = "Program for generating and displaying simple graphics to the "
		"graphics display monitor.";
	module->description = module_description;

	opt1 = G_define_option() ;
	static char opt1_key[] = "input";
	opt1->key = opt1_key;
	opt1->type       = TYPE_STRING ;
	opt1->required   = NO;
	static char opt1_description[] = "Name of file containing graphics command";
	opt1->description = opt1_description;
	static char opt1_gisprompt[] = "file,file,file";
	opt1->gisprompt = opt1_gisprompt;

	opt2 = G_define_option() ;
	static char opt2_key[] = "color";
	opt2->key = opt2_key;
	opt2->type       = TYPE_STRING ;
	static char opt2_answer[] = "white";
	opt2->answer = opt2_answer;
	opt2->options    = D_color_list();
	static char opt2_description[] = "Color selection graphics";
	opt2->description = opt2_description;

	hsize = vsize = 5. ;

	/* Check command line */

	if (G_parser(argc, argv))
		exit(-1);

	if (opt1->answer != NULL)
	{
	/* changed 1/4/91 jmoorman
		infile = G_fopen_old ("graph", opt1->answer, 
			G_find_file("graph", opt1->answer, "")) ;
		if (infile == NULL)
	*/
	    if ((infile = fopen(opt1->answer,"r")) == NULL)
		{
			G_usage();
			G_fatal_error ("Graph file <%s> not found",opt1->answer);
		}
	}
	else
		infile = stdin ;

	if (opt2->answer != NULL)
	{
		color = D_translate_color(opt2->answer) ;
		if (color == 0)
			G_fatal_error ("Don't know the color %s", opt2->answer) ;
	}

	if (R_open_driver() != 0)
		G_fatal_error ("No graphics device selected");

	if (D_get_cur_wind(window_name))
		G_fatal_error("No current window") ;

	if (D_set_cur_wind(window_name))
		G_fatal_error("Current window not available") ;

	if (D_get_screen_window(&t, &b, &l, &r))
		G_fatal_error("Getting screen window") ;

	/* Finish graphics setup */
	R_set_window(t, b, l, r) ;
	R_standard_color(color) ;

	/* Do the graphics */
	set_graph_stuff() ;
	set_text_size() ;
	graphics (infile) ;
	if (opt1->answer)
	    D_add_to_list(G_recreate_command());

	R_close_driver();

	exit(0);
}
