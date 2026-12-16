
#include <cstdlib>
#include <string.h>
#include "gis.h"
#include "edit.h"

int
main (int argc, char *argv[])
{
    char name[512];
    char *mapset;
    struct History hist;

    G_gisinit(argv[0]) ;
    if (argc < 2)
    {
	char prompt[] = "Which raster file needs an updated history";
	mapset = G_ask_cell_in_mapset(prompt, name);
	if (mapset == NULL) exit(0);
    }
    else
    {
	if (strlen(argv[1]) >= sizeof(name))
	    G_fatal_error("Map name is too long");
	snprintf(name, sizeof(name), "%s", argv[1]);
	mapset = G_find_cell (name, G_mapset());
	if (mapset == NULL)
	{
	    fprintf (stderr, "%s - raster file not found\n", argv[1]);
	    exit(1);
	}
    }
    if (G_read_history(name, mapset, &hist) < 0) {
        char type[] = "raster";
        G_short_history(name, type, &hist);
    }
    if(E_edit_history (&hist) > 0 && G_write_history (name, &hist) >= 0)
	fprintf (stdout,"History file for [%s] updated\n", name);
    else
	fprintf (stdout,"History file for [%s] not updated\n", name);
    exit(0);
}
