#include "imagery.h"
#include "imagery_training.h"

/* A multiband signature needs complete training pixels. */
void read_complete_training_row(int row, TrainingFiles *input)
{
    if (G_get_c_raster_row(input->train_fd, input->train_cell, row) < 0)
        G_fatal_error("Cannot read the training raster");
    const int columns = G_window_cols();
    for (int band = 0; band < input->nbands; band++)
    {
        CELL *cells = input->band_cell[band];
        if (G_get_c_raster_row(input->band_fd[band], cells, row) < 0)
            G_fatal_error("Cannot read a training band");
        for (int column = 0; column < columns; column++)
            if (G_is_c_null_value(cells + column))
                G_set_c_null_value(input->train_cell + column, 1);
    }
}

int read_training_map(CELL *classes, int row, int columns, TrainingFiles *input)
{
    read_complete_training_row(row, input);
    return lookup_training_classes(input->train_cell, columns, input->training_cats,
                        input->ncats, classes);
}
