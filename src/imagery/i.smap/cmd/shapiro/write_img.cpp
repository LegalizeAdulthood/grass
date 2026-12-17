#include <cstddef>

#include "imagery.h"
#include "bouman.h"

int write_img (
    unsigned char **img, const unsigned char *present, int ncols, int nrows,
    struct SigSet *S,            /* class parameters */
    struct parms *parms,         /* parms: command line parameters */
    struct files *files)         /* files: contains file to output */
{
    int row, col;
    if (!parms->quiet) fprintf (stderr, "Writing %s ... ", parms->output_map);

    for (row = 0; row < nrows; row++)
    {
        if (!parms->quiet) G_percent (row, nrows, 2);
        for (col = 0; col < ncols; col++)
        {
           if (!present[static_cast<std::size_t>(row) * ncols + col])
                   G_set_c_null_value(&files->cellbuf[col], 1);
           else
           {
                const int category = img[row][col];
                files->cellbuf[col] = (CELL)S->ClassSig[category].classnum;
           }
        }
        if (G_put_raster_row(files->output_fd, files->cellbuf, CELL_TYPE) < 0)
            return -1;
    }
    if (!parms->quiet) G_percent (row, nrows, 2);

    return 0;
}
