#include "imagery.h"
#include "signature.h"
#include "files.h"
#include "local_proto.h"

int compute_means (TrainingFiles *files, struct Signature *S)
{
    int n;
    int b;
    int nrows, ncols, row, col;
    CELL *classes, *cell;

    for (n = 0; n < S->nsigs; n++)       /* for each signature (aka classes) */
        for (b = 0; b < S->nbands; b++)  /* for each band file */
            S->sig[n].mean[b] = 0.0;

    nrows = G_window_rows();
    ncols = G_window_cols();
    classes = (CELL *) G_calloc (ncols, sizeof(CELL));

    fprintf (stderr, "Calculating class mean%s ...", S->nsigs==1?"":"s");

    for (row = 0; row < nrows; row++)
    {
        G_percent (row, nrows, 2);
        read_training_map (classes, row, ncols, files);
        for (b = 0; b < files->nbands; b++)     /* NOTE: files->nbands == S->nbands */
        {
            cell = files->band_cell[b];
            for (col = 0; col < ncols; col++)
            {
                n = classes[col];
                if (n < 0) continue;
                S->sig[n].mean[b] += cell[col];
            }
        }
    }
    G_percent (row, nrows, 2);
    for (n = 0; n < S->nsigs; n++)       /* for each signature (aka classes) */
        for (b = 0; b < S->nbands; b++)  /* for each band file */
            S->sig[n].mean[b] /= S->sig[n].npoints;
    G_free(classes);

    return 0;
}
