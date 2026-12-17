#include "gis.h"
#include "imagery.h"
#include "bouman.h"
#include "local_proto.h"

int closefiles (struct parms *parms, struct files *files)
{
    int n;

    if (!parms->quiet)
        fprintf (stderr, "Creating support files for %s\n", parms->output_map);
    for (n = 0; n < files->nbands; n++)
        G_close_cell (files->band_fd[n]);
    G_free(files->band_fd);
    G_free(files->cellbuf);
    if (G_close_cell(files->output_fd) < 0 ||
        G_write_cats(parms->output_map, &files->output_labels) < 0)
        G_fatal_error("Cannot finish SMAP raster output");
    G_free_cats(&files->output_labels);
    make_history (parms->output_map,
        parms->group, parms->subgroup, parms->sigfile);

    return 0;
}
