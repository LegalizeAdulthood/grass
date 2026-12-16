/*  r.weight2 	reclassify and  add or multiply  2 or more layer files
*/

#include <cstring>

#include <stdio.h>
#include <stdlib.h>
#include "gis.h"
#include "local_proto.h"
#include <string>

int
main (int argc, char *argv[])
{
	struct
	{
	    struct Option *output ;
	    struct Option *action ;
	    struct Option *title ;
	    struct Option *color ;
	} parm;
	struct GModule *module;

	int action = 0;
	std::string title;

	struct Range range;
	struct Colors colr;
	struct History hist;
	CELL min, max;

	G_gisinit (argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Non-interactive weighted overlay raster map layer analysis program.";

	/* Define the different options */

	parm.output = G_define_option() ;
	parm.output->key        = "output";
	parm.output->type       = TYPE_STRING;
	parm.output->required   = YES;
	parm.output->multiple   = NO;
	parm.output->gisprompt  = "new,cell,raster" ;
	parm.output->description= "Name of the output layer";

	parm.action = G_define_option() ;
	parm.action->key        = "action";
	parm.action->type       = TYPE_STRING;
	parm.action->required   = NO;
	static char add[] = "add";
	parm.action->answer     = add;
	parm.action->options    = "add,mult";
	parm.action->multiple    = NO;
	parm.action->description= "Mathematical operation to calculate weights" ;

	parm.color = G_define_option() ;
	parm.color->key        = "color";
	parm.color->type       = TYPE_STRING;
	parm.color->required   = NO;
	static char grey[] = "grey";
	parm.color->answer     = grey;
	parm.color->options    = "grey,wave,ramp";
	parm.color->multiple    = NO;
	parm.color->description= "Color table for the new layer";

	parm.title = G_define_option() ;
	parm.title->key        = "title";
	parm.title->type       = TYPE_STRING;
	parm.title->required   = NO;
	parm.title->multiple    = NO;
	parm.title->description= "Title for the new layer";


	if (G_parser(argc, argv))
		exit(-1);


	if (G_legal_filename(parm.output->answer) != 1)
	{
		char tmpbuf[100];
		sprintf (tmpbuf, "'%s' is not a legal file name", parm.output->answer);
		G_fatal_error("%s", tmpbuf);
		exit(-1);
	}
	action = 0;
	if (parm.action->answer)
	{
		if (!strcmp (parm.action->answer, "add"))
			action = 1;
		else if (!strcmp (parm.action->answer, "mult"))
			action = 2;
	}

	const int status = main_loop(parm.output->answer, action, title);
	if (status != 0)
	    return status;

	G_read_range (parm.output->answer, G_mapset (), &range);
	G_get_range_min_max (&range, &min, &max);

	if (!strcmp (parm.color->answer, "ramp"))
		G_make_ramp_colors (&colr, min, max);
	else if (!strcmp (parm.color->answer, "wave"))
		G_make_wave_colors (&colr, min, max);
	else
		G_make_grey_scale_colors (&colr, min, max);

	G_write_colors(parm.output->answer, G_mapset (), &colr) ;
	G_free_colors (&colr);
	G_short_history (parm.output->answer, "raster", &hist);
	G_write_history (parm.output->answer, &hist);
	if (!parm.title->answer)
	    parm.title->answer = title.data();
	G_put_cell_title (parm.output->answer, parm.title->answer);

	return (0);
}
