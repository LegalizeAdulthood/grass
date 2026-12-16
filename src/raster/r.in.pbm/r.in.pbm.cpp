#include <vector>
#include "gis.h"
#include "../pnm_header.h"

int
main (int argc, char *argv[])
{
	struct GModule *module;
	struct Option *inopt, *outopt;
	struct Flag *vflag;
	int verbose = 0;
	char *outname;
	struct Colors colors;
	FILE *infp;
	int nrows, ncols;
	struct Cell_head cellhd{};
	int outfd;
	int row, col;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Converts a PBM image file to a GRASS raster map.";

	inopt = G_define_option();
	inopt->key              = "input";
	inopt->type             = TYPE_STRING;
	inopt->required 	= YES;
	inopt->description      = "Name of existing PBM file.";

	outopt = G_define_option();
	outopt->key             = "output";
	outopt->type   		= TYPE_STRING;
	outopt->required        = YES;
	outopt->gisprompt	= "new,cell,raster";
	outopt->description     = "Name of new raster map.";

	vflag = G_define_flag();
	vflag->key              = 'v';
	vflag->description      = "verbose.";

	if(G_parser(argc, argv))
		return 1;

	verbose = vflag->answer;

	infp = fopen(inopt->answer, "rb");
	if (!infp)
		G_fatal_error("Unable to open PBM file.");

	outname = outopt->answer;

	G_init_colors(&colors);
	G_set_color(0,   0,   0,   0, &colors);
	G_set_color(1, 255, 255, 255, &colors);

    const std::string format = pnm_token(infp);
    if ((format != "P1" && format != "P4") ||
        !pnm_integer(infp, ncols) || !pnm_integer(infp, nrows) ||
        ncols <= 0 || nrows <= 0)
        G_fatal_error("Invalid PBM header");
    const bool packed = format == "P4";

	cellhd.rows = nrows;
	cellhd.cols = ncols;
	cellhd.proj = G_projection();
	cellhd.zone = G_zone();
	cellhd.ew_res = 1.0;
	cellhd.ns_res = 1.0;
	cellhd.south = 0.0;
	cellhd.north = (double) nrows;
	cellhd.west = 0.0;
	cellhd.east = (double) ncols;

	if (G_set_window(&cellhd) < 0)
		G_fatal_error("Cannot set raster dimensions");
	G_set_cell_format(0);

	outfd = G_open_cell_new(outname);
	if(outfd < 0)
		G_fatal_error("Unable to open output map.");

    const size_t width = static_cast<size_t>(ncols);
    const size_t row_bytes = packed ? (width + 7) / 8 : 0;
    std::vector<unsigned char> line(row_bytes);
    std::vector<CELL> cells(width);

    for (row = 0; row < nrows; ++row) {
        if (packed) {
            if (fread(line.data(), 1, row_bytes, infp) != row_bytes) {
                G_unopen_cell(outfd);
                G_fatal_error("Truncated PBM row %d", row + 1);
            }
            for (col = 0; col < ncols; ++col)
                cells[col] = (line[col / 8] >> (7 - col % 8)) & 1;
        }
        else {
            for (col = 0; col < ncols; ++col) {
                const int bit = pnm_skip_space(infp);
                if (bit != '0' && bit != '1') {
                    G_unopen_cell(outfd);
                    G_fatal_error("Invalid PBM pixel on row %d", row + 1);
                }
                cells[col] = bit - '0';
            }
        }
        if (G_put_c_raster_row(outfd, cells.data()) < 0) {
            G_unopen_cell(outfd);
            G_fatal_error("Error writing output map");
        }
        if (verbose)
            G_percent(row, nrows, 2);
    }

	if (G_close_cell(outfd) < 0)
		return 1;

	fclose(infp);

	if (verbose)
		fprintf(stderr, "Writing color table\n");

	if (G_write_colors(outname, G_mapset(), &colors) < 0)
		G_fatal_error("Unable to write color table.");

	G_free_colors(&colors);
	return 0;
}
