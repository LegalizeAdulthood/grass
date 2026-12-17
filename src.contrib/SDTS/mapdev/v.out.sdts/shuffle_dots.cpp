#include "sdts-prototypes.h"
#include "Vect.h"

/*code in this file borrowed from v.out.dlg--David Stigberg*/

/*
** reorganize Lines array, move DOTS, i.e., Lines of Type DOT (Sites) to
** end of  array.
*/

static int next_dot(struct Map_info *map, int lo);
static int next_undot(struct Map_info *map, int hi);

void shuffle_dots(struct Map_info *map)
{
    int hi, lo;

    lo = 0;
    hi = map->n_lines + 1;

    while (1)
    {
	lo = next_dot (map, lo);
	hi = next_undot (map, hi);

	if (lo > map->n_lines || hi < 1)
	    break;
	if (lo >= hi)
	    break;
	line_swap (map, lo, hi);
    }
}

static int next_dot(struct Map_info *map, int lo)
{
    while (++lo)
    {
	if (lo > map->n_lines || map->Line[lo].type == DOT)
	    break;
    }
    return (lo);
}

static int next_undot(struct Map_info *map, int hi)
{
    while (--hi)
    {
	if (map->Line[hi].type != DOT)
	    break;
    }
    return (hi);
}
