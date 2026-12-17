#include "imagery.h"
#include "files.h"

int closefiles (struct files *files)
{
    int n;


    G_close_cell(files->train_fd);
    G_free(files->train_cell);
    for (n = 0; n < files->nbands; n++)
    {
        G_close_cell(files->band_fd[n]);
        G_free(files->band_cell[n]);
    }
    G_free(files->band_fd);
    G_free(files->band_cell);
    G_free(files->training_cats);
    G_free_cats(&files->training_labels);
    return 0;
}
