#include <vector>
#include "gis.h"
#include "../pnm_header.h"

int
main (int argc, char *argv[])
{
	static CELL i0 = 0, i1 = 255;
	static FCELL f0 = 0.0f, f1 = 1.0f;

	struct GModule *module;
	struct Option *inopt, *outopt;
	struct Flag *vflag, *fflag;
	int verbose, isfp;
	char *outname;
	struct Colors colors;
	FILE *infp;
	int maxval;
	int nrows, ncols;
	struct Cell_head cellhd{};
	int outfd;
	int row, col;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Converts a PGM image file to a GRASS raster map.";

	inopt = G_define_option();
	inopt->key              = "input";
	inopt->type             = TYPE_STRING;
	inopt->required 	= YES;
	inopt->description      = "Name of existing PGM file.";

	outopt = G_define_option();
	outopt->key             = "output";
	outopt->type   		= TYPE_STRING;
	outopt->required        = YES;
	outopt->gisprompt	= "new,cell,raster";
	outopt->description     = "Name of new raster map.";

	vflag = G_define_flag();
	vflag->key              = 'v';
	vflag->description      = "Verbose.";

	fflag = G_define_flag();
	fflag->key              = 'f';
	fflag->description      = "Create floating-point map (0.0 - 1.0).";

	if(G_parser(argc, argv))
		return 1;

	verbose = vflag->answer;
	isfp = fflag->answer;

	infp = fopen(inopt->answer, "rb");
	if (!infp)
		G_fatal_error("Unable to open PGM file.");

	outname = outopt->answer;

	G_init_colors(&colors);
	if (isfp)
		G_add_f_raster_color_rule(&f0,   0,   0,   0,
					  &f1, 255, 255, 255,
					  &colors);
	else
		G_add_c_raster_color_rule(&i0,   0,   0,   0,
					  &i1, 255, 255, 255,
					  &colors);

    const std::string format = pnm_token(infp);
    if ((format != "P2" && format != "P5") ||
        !pnm_integer(infp, ncols) || !pnm_integer(infp, nrows) ||
        !pnm_integer(infp, maxval) || ncols <= 0 || nrows <= 0 ||
        maxval <= 0 || maxval > 65535)
        G_fatal_error("Invalid PGM header");
    const bool packed = format == "P5";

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

	outfd = G_open_raster_new(outname, isfp ? FCELL_TYPE : CELL_TYPE);
	if(outfd < 0)
		G_fatal_error("Unable to open output map.");

    std::vector<CELL> cells(isfp ? 0 : ncols);
    std::vector<FCELL> floating(isfp ? ncols : 0);
    for (row = 0; row < nrows; ++row) {
        for (col = 0; col < ncols; ++col) {
            int sample;
            if (packed) {
                sample = fgetc(infp);
                if (sample != EOF && maxval > 255) {
                    const int low = fgetc(infp);
                    sample = low == EOF ? EOF : sample * 256 + low;
                }
            }
            else if (!pnm_integer(infp, sample))
                sample = EOF;
            if (sample < 0 || sample > maxval) {
                G_unopen_cell(outfd);
                G_fatal_error("Invalid PGM sample on row %d", row + 1);
            }
            if (isfp)
                floating[col] = static_cast<FCELL>(sample) / maxval;
            else
                cells[col] = sample * 255 / maxval;
        }
        const int written = isfp ? G_put_f_raster_row(outfd, floating.data()) :
                                   G_put_c_raster_row(outfd, cells.data());
        if (written < 0) {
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
