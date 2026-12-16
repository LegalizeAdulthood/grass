
#include <cstdlib>
#include <string.h>
#include "gis.h"
#include "edit.h"

int
main (int argc, char *argv[])
{
    char name[512];
    char *mapset;
    struct Categories cats;
    static int vector = 0;
    int stat;

    G_gisinit(argv[0]) ;
    if (argc > 1 && strcmp (argv[1], "-v") == 0)
    {
	vector = 1;
	argc--;
	argv++;
    }
    if (argc < 2)
    {
	char vector_prompt[] = "Which vector file needs updated categories";
	char raster_prompt[] = "Which raster file needs updated categories";
	if (vector)
	    mapset = G_ask_vector_in_mapset(vector_prompt, name);
	else
	    mapset = G_ask_cell_in_mapset(raster_prompt, name);
	if (mapset == NULL) exit(0);
    }
    else
    {
	if (strlen(argv[1]) >= sizeof(name))
	    G_fatal_error("Map name is too long");
	snprintf(name, sizeof(name), "%s", argv[1]);
	if (vector)
	    mapset = G_find_vector (name, G_mapset());
	else
	    mapset = G_find_cell (name, G_mapset());
	if (mapset == NULL)
	{
	    fprintf (stderr, "%s - %s file not found\n", argv[1],
		vector?"vector":"raster");
	    exit(1);
	}
    }
    if (vector)
	stat = G_read_vector_cats (name, mapset, &cats);
    else
	stat = G_read_cats (name, mapset, &cats);
    if (stat < 0)
	G_init_cats(0, nullptr, &cats);

    if(!vector && G_raster_map_is_fp(name, mapset))
    {
        if (E_edit_fp_cats (name, &cats) < 0)
        {
            fprintf (stdout,"Category file for [%s] not updated\n", name);
	    exit(0);
        }
    }
    else
    {
        if(E_edit_cats (name, &cats, stat<0) < 0)
        {
	    fprintf (stdout,"Category file for [%s] not updated\n", name);
	    exit(0);
        }
    }
    stat = vector ? G_write_vector_cats(name, &cats) :
                    G_write_cats(name, &cats);
    G_free_cats(&cats);
    if (stat < 0)
        return 1;
    fprintf (stdout,"Category file for [%s] updated\n", name);
    exit(0);
}
