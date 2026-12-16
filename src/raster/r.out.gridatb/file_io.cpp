#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <vector>
#include "local_proto.h"

int gridatb(char *input, char *output, bool overwrite)
{
    char *mapset = G_find_cell(input, G_mapset());
    if (!mapset)
        G_fatal_error("Raster <%s> not found in the current mapset", input);
    std::error_code error;
    if (std::filesystem::exists(output, error) && !overwrite)
        G_fatal_error("File <%s> already exists", output);
    if (error)
        G_fatal_error("Cannot inspect <%s>: %s", output, error.message().c_str());

    struct Cell_head header;
    if (G_get_cellhd(input, mapset, &header) < 0 ||
        G_set_window(&header) < 0 || header.rows != G_window_rows() ||
        header.cols != G_window_cols())
        G_fatal_error("Cannot read raster <%s> using its stored dimensions", input);
    if (std::abs(header.ns_res - header.ew_res) >
        1e-8 * std::max(header.ns_res, header.ew_res))
        G_fatal_error("GRIDATB requires equal north-south and east-west resolutions");

    const int fd = G_open_cell_old(input, mapset);
    if (fd < 0)
        return 1;
    std::ofstream file(output);
    if (!file) {
        G_close_cell(fd);
        G_fatal_error("Cannot open output file <%s>", output);
    }
    char *title = G_get_cell_title(input, mapset);
    file << (title ? title : "") << '\n';
    file << header.cols << ' ' << header.rows << ' ' << std::fixed
         << std::setprecision(6) << header.ns_res << '\n';
    std::vector<DCELL> cells(header.cols);
    file << std::setprecision(2);
    for (int row = 0; row < header.rows; ++row) {
        G_percent(row, header.rows, 2);
        if (G_get_d_raster_row(fd, cells.data(), row) < 0) {
            G_close_cell(fd);
            return 1;
        }
        for (int col = 0; col < header.cols; ++col) {
            DCELL &value = cells[col];
            file << std::setw(9) << (G_is_d_null_value(&value) ? 9999.0 : value) << ' ';
            if ((col + 1) % 8 == 0 || col == header.cols - 1)
                file << '\n';
        }
    }
    G_percent(header.rows, header.rows, 2);
    G_close_cell(fd);
    file.close();
    return file ? 0 : 1;
}
