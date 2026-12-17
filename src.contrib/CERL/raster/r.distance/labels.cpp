#include <cstdlib>
#include "defs.h"

void
read_labels (struct Map *map)
{
    if (G_read_cats (map->name, map->mapset, &map->labels) < 0)
	exit(1);
}

char *
get_label (struct Map *map, CELL cat)
{


    return G_get_cat (cat, &map->labels);
}
