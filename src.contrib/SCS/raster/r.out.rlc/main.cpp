#include <cstdint>
#include <cstdlib>
#include <utility>
#include <vector>
#include <string.h>
#include <stdio.h>
#include "gis.h"

static void write_word(FILE *output, int value)
{
    const unsigned char bytes[] = {
        static_cast<unsigned char>(value >> 8), static_cast<unsigned char>(value)
    };
    if (fwrite(bytes, 1, sizeof(bytes), output) != sizeof(bytes))
        G_fatal_error("Cannot write the RLC file");
}

int main (int argc, char *argv[])
{
	struct History hist;
	struct Categories cats;
	struct Colors colr;
	struct Cell_head cellhd;
	int hist_ok, colr_ok, cats_ok;
	char *name, *mapset;
	const char *result;
	CELL *cell;
	int nrows, ncols;
	int row, col;
	int infd;
	FILE *outfd;
	int verbose;
	char *me;
	struct Option *parm1, *parm2;
	struct Flag *flag;
	struct GModule *module;


        G_gisinit (me = argv[0]);

        /* Set description */
        module              = G_define_module();
        module->description = ""\
        "Exports a GRASS raster to a RLC encoded binary file.";

        parm1 = G_define_option() ;
        parm1->key        = "input" ;
        parm1->type       = TYPE_STRING ;
        parm1->required   = YES ;
        parm1->gisprompt  = "old,cell,raster" ;
        parm1->description= "raster map to export" ;

        parm2  = G_define_option() ;
        parm2->key        = "output" ;
        parm2->type       = TYPE_STRING ;
        parm2->required   = YES ;
        parm2->gisprompt  = "old,cell,raster" ;
        parm2->description= "export file name" ;

	flag = G_define_flag();
	flag->key = 'v';
	flag->description = "run verbose";

	if (G_parser(argc, argv))
		exit(-1);

        name = parm1->answer;
        result = parm2->answer;
	verbose = 1;

	if (flag->answer == 0)
			verbose = 0;

	mapset = G_find_cell2 (name, "");
	if (mapset == NULL)
	{
		char buf[200];
		sprintf (buf, "cell file [%s] not found", name);
		G_fatal_error("%s", buf);
	}

	infd = G_open_cell_old (name, mapset);
	if (infd < 0)
		exit(1);
	if (G_get_cellhd (name, mapset, &cellhd) < 0)
		exit(1);
	cell = G_allocate_cell_buf();
	nrows = G_window_rows();
	ncols = G_window_cols();

    if (nrows <= 0 || ncols <= 0 || nrows > INT16_MAX || ncols >= INT16_MAX)
        G_fatal_error("Raster dimensions exceed the RLC output format");
    outfd = fopen(result, "wb");
    if (!outfd)
        G_fatal_error("Cannot create %s", result);

    write_word(outfd, nrows); /* Number of rows. */
    write_word(outfd, ncols); /* Number of columns. */
    if (verbose)
        fprintf(stdout, "percent complete: ");
    std::vector<std::pair<int, int>> runs;
    for (row = 0; row < nrows; row++)
    {
        if (verbose)
            G_percent(row, nrows, 10);
        if (G_get_c_raster_row(infd, cell, row) < 0)
            G_fatal_error("Cannot read raster row %d", row + 1);

        /* Store one-based, right-to-left runs with an exclusive end. */
        runs.clear();
        int start = 0;
        for (int position = 1; position <= ncols; position++)
        {
            const CELL value = cell[ncols - position];
            const bool set = value != 0 && !G_is_c_null_value(&value);
            if (set && !start)
                start = position;
            else if (!set && start)
            {
                runs.emplace_back(start, position);
                start = 0;
            }
        }
        if (start)
            runs.emplace_back(start, ncols + 1);
        write_word(outfd, static_cast<int>(runs.size()));
        for (const std::pair<int, int> &run : runs)
        {
            write_word(outfd, run.first);
            write_word(outfd, run.second);
        }
    }
	if (verbose)
		G_percent (row, nrows, 10);

	G_close_cell(infd);
	G_free(cell);
	return fclose(outfd) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
