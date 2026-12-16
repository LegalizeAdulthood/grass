#include <cmath>
#include <fstream>
#include <string>
#include <vector>
#include "local_proto.h"

int gridatb(char *input, char *output, bool overwrite)
{
    if (!overwrite && G_find_cell(output, G_mapset()))
        G_fatal_error("Raster <%s> already exists", output);

    std::ifstream file(input);
    if (!file)
        G_fatal_error("Cannot open GRIDATB file <%s>", input);

    std::string title;
    struct Cell_head header{};
    if (!std::getline(file, title) ||
        !(file >> header.cols >> header.rows >> header.ns_res) ||
        header.cols <= 0 || header.rows <= 0 ||
        !std::isfinite(header.ns_res) || header.ns_res <= 0)
        G_fatal_error("Invalid GRIDATB header in <%s>", input);
    if (!title.empty() && title.back() == '\r')
        title.pop_back();
    header.ew_res = header.ns_res;
    header.north = header.ns_res * header.rows;
    header.east = header.ew_res * header.cols;

    if (G_set_window(&header) < 0 || header.rows != G_window_rows() ||
        header.cols != G_window_cols())
        G_fatal_error("Cannot set GRIDATB raster dimensions");

    const int fd = G_open_raster_new(output, FCELL_TYPE);
    if (fd < 0)
        return 1;
    std::vector<FCELL> cells(header.cols);
    for (int row = 0; row < header.rows; ++row) {
        G_percent(row, header.rows, 2);
        for (FCELL &value : cells) {
            if (!(file >> value)) {
                G_unopen_cell(fd);
                G_fatal_error("Invalid GRIDATB value on row %d", row + 1);
            }
            if (value >= 9999.0)
                G_set_f_null_value(&value, 1);
        }
        if (G_put_f_raster_row(fd, cells.data()) < 0) {
            G_unopen_cell(fd);
            return 1;
        }
    }
    G_percent(header.rows, header.rows, 2);
    if (G_close_cell(fd) < 0)
        return 1;
    return G_put_cell_title(output, title.data()) < 0 ? 1 : 0;
}
