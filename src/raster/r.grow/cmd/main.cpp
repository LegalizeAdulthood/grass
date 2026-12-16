#include "gis.h"
#include <array>
#include <utility>
#include <vector>

int main(int argc, char *argv[])
{
    struct Colors colr;
    struct Categories cats;
	struct GModule *module;
    struct Option *opt1, *opt2;
    struct Flag *flagq, *flagb ;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Generates an output raster map layer "
		"with contiguous areas grown by one cell (pixel).";

    opt1 = G_define_option() ;
    opt1->key        = "input" ;
    opt1->type       = TYPE_STRING ;
    opt1->required   = YES ;
    opt1->gisprompt  = "old,cell,raster" ;
    opt1->description= "Name of existing input raster file" ;

    opt2 = G_define_option() ;
    opt2->key        = "output" ;
    opt2->type       = TYPE_STRING ;
    opt2->required   = YES ;
    opt2->gisprompt  = "new,cell,raster" ;
    opt2->description= "Name of output raster file" ;

    flagb = G_define_flag() ;
    flagb->key         = 'b' ;
    flagb->description = "Binary map output" ;

    flagq = G_define_flag() ;
    flagq->key         = 'q' ;
    flagq->description = "Quiet" ;

    if (G_parser(argc, argv))
        return 1;

    char *input = opt1->answer;
    char *output = opt2->answer;
    const bool verbose = !flagq->answer;
    const bool binary = flagb->answer != 0;
    if (G_legal_filename(output) < 0)
        G_fatal_error("Invalid output name <%s>", output);

    /* Check the input raster. */
    char any_mapset[] = "";
    char *mapset = G_find_cell2(input, any_mapset);
    if (!mapset)
        G_fatal_error("Input raster <%s> not found", input);

    /* Open the input for reading and output for writing. */
    const int input_fd = G_open_cell_old(input, mapset);
    if (input_fd < 0)
        G_fatal_error("Unable to open <%s>", input);
    const int output_fd = G_open_cell_new(output);
    if (output_fd < 0)
        G_fatal_error("Unable to create <%s>", output);

    bool colors_available = false;
    if (!binary) {
        if (G_read_cats(input, mapset, &cats) < 0)
            G_fatal_error("Unable to read categories of <%s>", input);
        colors_available = G_read_colors(input, mapset, &colr) >= 0;
    }

    const int nrows = G_window_rows();
    const int ncols = G_window_cols();
    std::array<std::vector<CELL>, 3> rows{std::vector<CELL>(ncols),
        std::vector<CELL>(ncols), std::vector<CELL>(ncols)};
    std::vector<CELL> result(ncols);
    if (G_get_map_row(input_fd, rows[1].data(), 0) < 0)
        G_fatal_error("Unable to read <%s>", input);

    if (verbose)
        fprintf(stderr, "percent complete: ");
    for (int row = 0; row < nrows; ++row) {
        if (row + 1 < nrows && G_get_map_row(input_fd, rows[2].data(), row + 1) < 0)
            G_fatal_error("Unable to read row %d of <%s>", row + 2, input);

        for (int col = 0; col < ncols; ++col) {
            const CELL original = rows[1][col];
            if (original > 0)
                result[col] = binary ? 1 : original;
            else if (original == 0 &&
                     ((col > 0 && rows[1][col - 1] > 0) ||
                      (col + 1 < ncols && rows[1][col + 1] > 0) ||
                      (row > 0 && rows[0][col] > 0) ||
                      (row + 1 < nrows && rows[2][col] > 0)))
                result[col] = 1;
            else
                result[col] = 0;
        }
        if (G_put_c_raster_row(output_fd, result.data()) < 0)
            G_fatal_error("Unable to write output row %d", row + 1);
        rows[0].swap(rows[1]);
        rows[1].swap(rows[2]);
        if (verbose)
            G_percent(row, nrows, 10);
    }
    if (verbose)
        G_percent(nrows, nrows, 10);
    G_close_cell(input_fd);
    if (G_close_cell(output_fd) < 0)
        G_fatal_error("Unable to close <%s>", output);

    if (!binary) {
        if (G_write_cats(output, &cats) < 0)
            G_warning("Unable to write categories for <%s>", output);
        G_free_cats(&cats);
        if (colors_available) {
            if (G_write_colors(output, G_mapset(), &colr) < 0)
                G_warning("Unable to write colors for <%s>", output);
            G_free_colors(&colr);
        }
    }
    return 0;
}
