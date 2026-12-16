#include <string>
#include <vector>
#include "gis.h"
#include "histogram.h"

int check_stats(char *name, bool command_mode)
{
    char *mapset = G_mapset();
    const RASTER_MAP_TYPE type = G_raster_map_type(name, mapset);

    /* Return 1 if the terminal frontend needs to pause, or 0 if declined. */
    if (!command_mode) {
        const std::string prompt =
            std::string("Update the stats (histogram,range) for [") + name + "]? ";
        if (!G_yes(prompt.c_str(), 0))
            return 0;
    }

    /* Always calculate when requested by the command-line flag. */
    fprintf(stdout, "\n  Updating the stats for [%s]\n\n", name);

    struct Cell_head header;
    if (G_get_cellhd(name, mapset, &header) < 0 ||
        G_set_window(&header) < 0)
        return -1;
    const int fd = G_open_cell_old(name, mapset);
    if (fd < 0)
        return -1;

    const int rows = G_window_rows();
    const int cols = G_window_cols();
    std::vector<CELL> cells(cols);
    const bool floating = type != CELL_TYPE;
    std::vector<DCELL> floating_cells(floating ? cols : 0);

    struct Cell_stats stats;
    struct Range range;
    struct FPRange fp_range;
    G_init_cell_stats(&stats);
    G_init_range(&range);
    G_init_fp_range(&fp_range);

    int row;
    for (row = 0; row < rows; ++row) {
        if (G_get_c_raster_row_nomask(fd, cells.data(), row) < 0)
            break;
        G_update_cell_stats(cells.data(), cols, &stats);

        if (floating) {
            if (G_get_d_raster_row_nomask(fd, floating_cells.data(), row) < 0)
                break;
            for (DCELL value : floating_cells)
                G_update_fp_range(value, &fp_range);
        }
    }
    G_close_cell(fd);

    CELL maximum, ignored;
    G_set_c_null_value(&maximum, 1);
    int status = -1;
    if (row == rows) {
        G_rewind_cell_stats(&stats);
        CELL category;
        long count;
        while (G_next_cell_stat(&category, &count, &stats))
            G_update_range(category, &range);
        G_get_range_min_max(&range, &ignored, &maximum);
        if (G_write_histogram_cs(name, &stats) > 0)
            status = floating ? G_write_fp_range(name, &fp_range) :
                                G_write_range(name, &range);
    }
    G_free_cell_stats(&stats);
    if (status < 0)
        return -1;

    struct Categories cats;
    const bool existing = G_read_raster_cats(name, mapset, &cats) >= 0;
    if (G_is_c_null_value(&maximum))
        maximum = 0;
    if (!existing)
        G_init_cats(maximum, nullptr, &cats);
    if (!existing || cats.num != maximum) {
        cats.num = maximum;
        fprintf(stdout, "   Updating the number of categories for [%s]\n\n", name);
        status = G_write_raster_cats(name, &cats);
    }
    G_free_cats(&cats);
    return status < 0 ? -1 : 1;
}
