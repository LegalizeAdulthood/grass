/****************************************************************************
 * compress_cell converts straight grid_cell files into compressed grid_cell
 * files.  Compressed files have the following format:
 *
 *  - Array of addresses pointing to the internal start of each row
 *    First byte of each row is the nuber of bytes per cell for that row
 *    Remainder of the row is a series of byte groups that describe the data:
 *        First byte: number of cells that contain the category given by second
 *        Next byte(s): category number. The number of bytes is determined
 *                      by the number of bytes in a cell
 *
 * The normal G_open_cell(), and G_put_raster_row() do the compression
 * This program must only check that the file is not a reclass file and
 * is not already compressed.
 *
 * The only trick is to preserve the support files
 *
 *****************************************************************************/

#include <stdlib.h>
#include "../compress.h"

int main (int argc, char *argv[])
{
    int stat ;
    int n;
    char *name;
	struct GModule *module;
    struct Option *map;
    struct Flag *uncompress, *quiet;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Compresses and decompresses raster files.";

    map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->required = YES;
	map->gisprompt  = "old,cell,raster" ;
    map->multiple = YES;
    map->description = "Name of existing raster map(s)";

    uncompress = G_define_flag();
    uncompress->key = 'u';
    uncompress->description = "Uncompress the map";

    quiet = G_define_flag() ;
    quiet->key         = 'q' ;
    quiet->description = "Run quietly" ;


    if (G_parser(argc,argv))
	exit(1);
    stat = 0;
    for (n = 0; (name = map->answers[n]) != nullptr; n++)
	if (compress_raster(name, uncompress->answer, quiet->answer))
	    stat = 1;
    exit (stat);
}
