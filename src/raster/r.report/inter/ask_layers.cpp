#include <cstdlib>
#include "global.h"

int ask_layers (void)
{
    char blank[] = "";
    char second[] = "Enter a second map, if you want a coincidence tabulation";
    char another[] = "Enter another map";
    char *prompt;
    char name[256];
    char *mapset;

    G_clear_screen();
    fprintf (stdout,"You may run a report on a single raster map, or on many maps.\n");
    fprintf (stdout,"A single map will produce a simple tabulation report.\n");
    fprintf (stdout,"Multiple maps will produce a multi-level coincidence tabulation report.\n");

    layer = NULL;

    for (nlayers = 0;;nlayers++)
    {
	if (nlayers==0)
	    prompt = blank;
	else if (nlayers==1)
	{
	    prompt = second;
	    G_set_ask_return_msg("if you only want a simple report");
	}
	else
	{
	    prompt = another;
	    G_set_ask_return_msg("if you have selected all the maps for the report");
	}
	mapset = G_ask_cell_old (prompt, name);
	if (mapset == NULL) break;

	layer = (struct layer *) G_realloc (layer, (nlayers+1) * sizeof(struct layer));
	layer[nlayers].name = G_store(name);
	layer[nlayers].mapset = G_store(mapset);
    }
    if (nlayers == 0) exit(0);

    return 0;
}
