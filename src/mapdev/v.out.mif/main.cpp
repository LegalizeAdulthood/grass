/*
 *   v.out.mif
 *
 */

#include "gis.h"
#include "plot.h"
#include <stdlib.h>

int
main (int argc, char *argv[])
{
    char any_mapset[] = "";
    struct Option *opt1, *opt2, *opt3;
    struct Colors colors;
    struct Categories categories;
    struct GModule *module;

	G_gisinit(argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Exports GRASS vector map to MapInfo vector file";

	opt1 = G_define_option() ;
	opt1->key        = "input" ;
	opt1->type       = TYPE_STRING ;
	opt1->required   = YES ;
	opt1->multiple   = NO ;
	opt1->description= "Name of existing vector map to be exported" ;

	opt2 = G_define_option() ;
	opt2->key        = "output" ;
	opt2->type       = TYPE_STRING ;
	opt2->required   = NO ;
	opt2->multiple   = NO ;
	opt2->description= "Prefix for MIF/MID file " ;

	opt3 = G_define_option() ;
	opt3->key        = "color" ;
	opt3->type       = TYPE_STRING ;
	opt3->required   = NO ;
	opt3->multiple   = NO ;
	opt3->description= "Name of colortable" ;

	/* Check command line */
	if (G_parser(argc, argv))
		exit(-1);

    char *map_name = opt1->answer;
    const char *filename = opt2->answer ? opt2->answer : opt1->answer;

    struct Colors *palette = nullptr;
    if (opt3->answer) {
        char *color_name = opt3->answer;
        char *color_mapset = G_find_file("colr", color_name, any_mapset);
        if (!color_mapset)
            G_fatal_error("Color table <%s> not found", color_name);
        if (G_read_colors(color_name, color_mapset, &colors) < 0)
            G_fatal_error("Color table <%s> could not be read", color_name);
        palette = &colors;
    }

    /* Make sure map is available */
    char *mapset = G_find_vector2(map_name, any_mapset);
    if (!mapset)
        G_fatal_error("Vector file <%s> not available", map_name);

    const bool has_categories = G_read_vector_cats(map_name, mapset, &categories) == 0;
    export_mapinfo(map_name, mapset, filename, palette,
                   has_categories ? &categories : nullptr);
    if (has_categories)
        G_free_cats(&categories);
    if (palette)
        G_free_colors(palette);

    return EXIT_SUCCESS;
}
