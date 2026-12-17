#include "tape.h"

int put_image(int band, int row, int found)
{
    const int file = tape.band[band].fd;
    if (found && tape.n >= IMAGE_DATA_START + tape.lastcol - 1)
        return put_row(file, tape.buf + IMAGE_DATA_START + tape.firstcol - 1, row) >= 0;
    if (tape.n <= 0)
        return 0;
    G_warning("Missing or short Thematic Mapper row %d band %d", row + tape.firstrow, band + 1);
    G_zero(tape.cellbuf, G_window_cols() * sizeof(CELL));
    return G_put_raster_row(file, tape.cellbuf, CELL_TYPE) >= 0;
}
