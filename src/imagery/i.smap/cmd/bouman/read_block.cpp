#include <cstddef>

#include "imagery.h"
#include "bouman.h"
#include "region.h"

int read_block (
    CELL ***img,           /* img[band][row[col] */
    struct Region *region,
    struct files *files,
    unsigned char *present,
    int width
)
{
    int band, row, col;

    for (band = 0; band < files->nbands; band++)
    {
        for (row = region->ymin; row < region->ymax; row++)
        {
            if (G_get_c_raster_row(files->band_fd[band], files->cellbuf, row) < 0)
                G_fatal_error("Cannot read an imagery band");
            for (col = region->xmin; col < region->xmax; col++)
            {
                const CELL value = files->cellbuf[col];
                img[band][row - region->ymin][col - region->xmin] = value;
                if (!G_is_c_null_value(&value))
                    present[static_cast<std::size_t>(row) * width + col] = 1;
            }
        }
    }

    return 0;
}
