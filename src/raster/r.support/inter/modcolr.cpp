
#include <cstdlib>
#include <string.h>
#include "gis.h"

int
main (int argc, char *argv[])
{
    int stat;
    char name[512];
    char *mapset;
    struct Colors pcolr;

    G_gisinit(argv[0]) ;
    if (argc < 2)
    {
	char prompt[] = "Which raster file needs a color table";
	mapset = G_ask_cell_old(prompt, name);
	if (mapset == NULL) exit(0);
    }
    else
    {
	if (strlen(argv[1]) >= sizeof(name))
	    G_fatal_error("Map name is too long");
	snprintf(name, sizeof(name), "%s", argv[1]);
	char any_mapset[] = "";
	mapset = G_find_cell(name, any_mapset);
	if (mapset == NULL)
	{
	    fprintf (stderr, "%s - raster file not found\n", name);
	    exit(1);
	}
    }
    if((stat = G_make_colors (name, mapset, &pcolr)) >= 0)
    {
	if (stat > 0) {
	    stat = G_write_colors(name, mapset, &pcolr);
	    G_free_colors(&pcolr);
	    if (stat < 0)
	        return 1;
	}
	if (stat >= 0)
	    fprintf (stdout,"Color table for [%s] updated\n", name);
    }
    exit(0);
}
