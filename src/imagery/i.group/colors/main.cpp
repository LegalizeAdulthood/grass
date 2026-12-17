#include <cstdio>
#include <cstdlib>
#include <memory>

#include "imagery.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }

    G_gisinit(argv[0]);
    char *group = argv[1];
    Ref group_ref{};
    I_init_group_ref(&group_ref);
    const std::unique_ptr<Ref, decltype(&I_free_group_ref)> reference(&group_ref, I_free_group_ref);
    if (G_legal_filename(group) < 0 ||
        I_get_group_ref(group, &group_ref) <= 0 || group_ref.nfiles == 0)
    {
        G_warning("Imagery group [%s] has no rasters", group);
        return EXIT_FAILURE;
    }

    char title[1024];
    snprintf(title, sizeof(title), "LOCATION: %s  MAPSET: %s  GROUP: %s",
             G_location(), G_mapset(), group);
    if (!I_ask_ref_colors(title, &group_ref))
        return EXIT_SUCCESS;
    if (I_put_group_ref(group, &group_ref) <= 0)
    {
        G_warning("Cannot write the imagery group colors");
        return EXIT_FAILURE;
    }
    fprintf(stderr, "Group colors updated\n");
    return EXIT_SUCCESS;
}
