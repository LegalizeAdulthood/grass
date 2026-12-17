#include <cstdlib>

#include "imagery.h"
#include "files.h"
/* #include "local_proto.h" */

int read_data (TrainingFiles *files, struct SigSet *S)
{
    int n;
    int b;
    int nrows, ncols, row, col;
    CELL *classes;
    struct ClassData *Data;

    nrows = G_window_rows();
    ncols = G_window_cols();
    classes = (CELL *) G_calloc (ncols, sizeof(CELL));

    fprintf (stderr, "Reading image data ...");

    for (row = 0; row < nrows; row++)
    {
        G_percent (row, nrows, 2);
        read_training_map (classes, row, ncols, files);

        for (col = 0; col < ncols; col++)
        {
            n = classes[col];
            if (n < 0) continue;
            Data = &S->ClassSig[n].ClassData;
            if (Data->count >= Data->npixels)
                G_fatal_error("Training data changed while reading the imagery group");
            for (b = 0; b < files->nbands; b++)
                Data->x[Data->count][b] = static_cast<double>(files->band_cell[b][col]);
            Data->count++;
        }
    }
    G_percent (row, nrows, 2);
    G_free(classes);
    for (n = 0; n < S->nclasses; n++)
        if (S->ClassSig[n].ClassData.count != S->ClassSig[n].ClassData.npixels)
            G_fatal_error("Training data changed while reading the imagery group");

    return 0;
}
