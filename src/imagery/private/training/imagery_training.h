#ifndef GRASS_IMAGERY_TRAINING_H
#define GRASS_IMAGERY_TRAINING_H

#include "gis.h"

struct TrainingFiles
{
    int train_fd;
    CELL *train_cell;
    int ncats;
    CELL *training_cats;
    Categories training_labels;

    int *band_fd;
    CELL **band_cell;
    int nbands;
};

int open_training_files(char *group, char *subgroup, char *training_map, TrainingFiles *input);
int close_training_files(TrainingFiles *input);
int read_training_labels(char *training_map, TrainingFiles *input);
CELL *open_training_cell(char *name, char *mapset, int *descriptor);
void read_complete_training_row(int row, TrainingFiles *input);
int read_training_map(CELL *classes, int row, int columns, TrainingFiles *input);
int lookup_training_classes(CELL *categories, int count, CELL *known,
                            int known_count, CELL *classes);

#endif
