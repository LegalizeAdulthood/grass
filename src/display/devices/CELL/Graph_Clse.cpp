/*
 * Close down the graphics processing.  This gets called only at driver
 * termination time.
 */
#include <cstdio>
#include <stdlib.h>

#include "cell.h"
#include "gis.h"


extern int screen_top;
extern int screen_left;
extern int screen_bottom;
extern int screen_right;

int Graph_Close (void)
{
    struct Cell_head Window = {};
    CELL *Cellbuf;
    struct Colors Color;
    int newmap;
    int row, i;
    char default_name[] = FILE_NAME;
    char *mapName = std::getenv("GRASS_CELL_MAP");
    if (!mapName || !*mapName)
        mapName = default_name;
    else if (G_legal_filename(mapName) < 0 || G_find_cell2(mapName, G_mapset()))
        G_fatal_error("Invalid or existing CELL driver output map <%s>", mapName);

    if (!Temp_fp)
        return 0;

    /* now copy temp file into cell file */
    /* and write color table */

    fseek (Temp_fp, 0L, 0);
    Window.north=screen_bottom;
    Window.east=screen_right;
    Window.south=screen_top;
    Window.west=screen_left;
    Window.proj=0;
    Window.zone=0;
    Window.ew_res=1;
    Window.ns_res=1;

    if (G_set_window(&Window) < 0)
        G_fatal_error("Cannot set CELL driver raster dimensions");

    Cellbuf = G_allocate_cell_buf ();
    if ((newmap = G_open_cell_new(mapName)) == -1)
	G_fatal_error("Error creating map '%s'\n", mapName);


    for (row = screen_top; row < screen_bottom; row++)
    {
	if (0 >= fread (Row_buf, 1, screen_right - screen_left, Temp_fp))
	{
	    fprintf (stderr, "Error reading tmp file in CELL driver\n");
	    break;
	}
	for (i = 0 ; i < screen_right - screen_left ; i++)
	    Cellbuf[i] = Row_buf[i];
	G_put_raster_row (newmap, Cellbuf, CELL_TYPE);
    }

    G_close_cell (newmap);

    /* and now color table */
    G_init_colors (&Color);
    for (i = 0 ; i < 256 ; i++)
    {
	G_set_color (i, Color_table[i][0], Color_table[i][1], Color_table[i][2],
	    &Color);
    }
    G_write_colors (mapName, G_mapset(), &Color);

    G_free_colors(&Color);
    G_free(Cellbuf);
    G_free(Row_buf);
    fclose(Temp_fp);
    Temp_fp = nullptr;
    std::remove(Filename);
    G_free(Filename);

    return 0;
}
