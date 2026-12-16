#include <cctype>
#include <cstdlib>
#include <cstring>
#include "gis/gis_terminal.h"
#include "gis.h"

static int input(char *buffer, int reverse, const char *separator);

int main (int argc, char *argv[])
{
    int fd;
    CELL *cell;
    struct Cell_head region;
    int nrows, ncols;
    int col;
    int projection;
    char buf[1024], buf1[1024], buf2[1024];
    char *ebuf, *nbuf;
    double east, north;

    char *mapset;
    char any_mapset[] = "";

	struct GModule *module;
    struct
    {
	struct Option *mask, *input, *fs;
    } parm;
    struct
    {
	struct Flag *reverse;
    } flag;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Examines and filters lists of points constituting lines "
		"to determine if they fall within current region and mask "
		"and optionally an additional raster map.";

    parm.mask = G_define_option();
    parm.mask->key = "mask";
    parm.mask->description="Raster map used to mask points";
    parm.mask->gisprompt="old,cell,raster";
    parm.mask->type = TYPE_STRING;
    parm.mask->multiple = NO;
    parm.mask->required = NO;

    parm.input = G_define_option();
    parm.input->key = "input";
    parm.input->description="Unix input containing point list";
    parm.input->type = TYPE_STRING;
    parm.input->multiple = NO;
    parm.input->required = NO;

    parm.fs = G_define_option();
    parm.fs->key = "fs";
    parm.fs->description="Input field separater character";
    parm.fs->type = TYPE_STRING;
    parm.fs->multiple = NO;
    parm.fs->required = NO;

    flag.reverse = G_define_flag();
    flag.reverse->key = 'r';
    flag.reverse->description = "Coordinates are reversed: north east";

    if (G_parser(argc, argv))
	    exit(1);

    G_get_window (&region);
    nrows = G_window_rows();
    ncols = G_window_cols();
    cell = G_allocate_cell_buf();
    projection = G_projection();

    for (col = 0; col < ncols; col++)
	cell[col] = 1;			/* in case there is no mask */

    if (parm.mask->answer)
    {
	mapset = G_find_cell(parm.mask->answer, any_mapset);
	if (mapset == NULL)
	{
	    G_fatal_error("<%s> raster map not found", parm.mask->answer);
	}
	fd = G_open_cell_old (parm.mask->answer, mapset);
	if (fd < 0) exit(1);
    }
    else
	fd = G_maskfd();

    if (parm.input->answer)
    {
	if (freopen (parm.input->answer, "r", stdin) == NULL)
	{
	    perror (parm.input->answer);
	    exit(1);
	}
    }
    while (input(buf, flag.reverse->answer, parm.fs->answer))
    {
        if (parm.fs->answer && *parm.fs->answer) {
            const char separator = *parm.fs->answer;
            const char *first = strchr(buf, separator);
            if (!first || first == buf)
                continue; /* not a coordinate pair line */
            const char *second = strchr(first + 1, separator);
            const char *end = second ? second : buf + strlen(buf);
            memcpy(buf1, buf, first - buf);
            buf1[first - buf] = '\0';
            memcpy(buf2, first + 1, end - first - 1);
            buf2[end - first - 1] = '\0';
            G_strip(buf1);
            G_strip(buf2);
        }
        else if (sscanf(buf, "%1023s %1023s", buf1, buf2) != 2)
            continue; /* not a coordinate pair line */

        ebuf = flag.reverse->answer ? buf2 : buf1;
        nbuf = flag.reverse->answer ? buf1 : buf2;
        if (!G_scan_northing(nbuf, &north, projection))
            continue; /* not a valid northing */
        if (!G_scan_easting(ebuf, &east, projection))
            continue; /* not a valid easting */

        /* convert north,east to row,col and check if they fall in the region */
        const double row = G_northing_to_row(north, &region);
        const double column = G_easting_to_col(east, &region);
        if (!(row >= 0 && row < nrows && column >= 0 && column < ncols))
            continue;
        col = static_cast<int>(column);

        if (fd >= 0 && G_get_map_row(fd, cell, static_cast<int>(row)) < 0)
            G_fatal_error("Unable to read raster mask");
        if (cell[col]) {
            fputs(buf, stdout);
            if (!strchr(buf, '\n'))
                fputc('\n', stdout);
        }
    }
    if (fd >= 0 && parm.mask->answer)
        G_close_cell(fd);
    G_free(cell);
    return 0;
}

static int input(char *buf, int reverse, const char *fs)
{
    if (!fs)
        fs = " ";
    if (gis_isatty(0))
        fprintf(stderr, "%s%s%s%s[text] >",
                reverse ? "north" : "east", fs,
                reverse ? "east" : "north", fs);
    return fgets(buf, 1024, stdin) != nullptr;
}
