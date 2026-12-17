#include <cstdlib>

#include "imagery.h"
#include "imagery_training.h"
int
open_training_files (char *group, char *subgroup, char *training_map,
                     TrainingFiles *files)
{
    struct Ref Ref;     /* subgroup reference list */
    int n;


    if (!I_get_subgroup_ref (group, subgroup, &Ref))
    {
        fprintf (stderr,
             "ERROR: unable to read REF file for subgroup [%s] in group [%s]\n",
                subgroup, group);
        exit(1);
    }
    if (Ref.nfiles <= 0)
    {
        fprintf (stderr, "ERROR: subgroup [%s] in group [%s] contains no files\n",
                subgroup, group);
        exit(1);
    }

    /* allocate file descriptors, and array of io buffers */
    files->nbands    = Ref.nfiles;
    files->band_fd   = (int *) G_calloc (Ref.nfiles, sizeof(int));
    files->band_cell = (CELL **) G_calloc (Ref.nfiles, sizeof(CELL *));

    /* open all maps for reading */
    files->train_cell = open_training_cell (training_map, NULL, &files->train_fd);
    for (n = 0; n < Ref.nfiles; n++)
        files->band_cell[n] =
             open_training_cell (Ref.file[n].name, Ref.file[n].mapset,
                 &files->band_fd[n]);
    I_free_group_ref(&Ref);

    return 0;
}
