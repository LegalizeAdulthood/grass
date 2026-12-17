#include "imagery.h"
#include "imagery_training.h"

int read_training_labels (char *training_map, TrainingFiles *files)
{
    char *mapset;
    char *map;

    map = training_map;
    mapset = G_find_cell (map, "");
    if (G_read_cats(map, mapset, &files->training_labels) < 0)
    {
        char title[] = "";
        G_init_cats(0, title, &files->training_labels);
    }

    return 0;
}
