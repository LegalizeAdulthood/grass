#include "gis.h"

int make_history (char *name, char *group, char *subgroup, char *sigfile)
{
    struct History hist;

    if(G_read_history (name, G_mapset(), &hist) >= 0)
    {
        snprintf (hist.datsrc_1, sizeof(hist.datsrc_1), "Group/subgroup: %s/%s", group, subgroup);
        snprintf (hist.datsrc_2, sizeof(hist.datsrc_2), "Sigset file: %s", sigfile);
        G_write_history (name, &hist);
    }

    return 0;
}
