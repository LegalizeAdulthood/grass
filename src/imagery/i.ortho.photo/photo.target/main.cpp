#include <cstdio>
#include <cstdlib>

#include "imagery.h"
#include "local_proto.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }
    G_gisinit(argv[0]);
    char *group = argv[1];
    if (G_legal_filename(group) < 0 || !I_find_group(group))
    {
        G_warning("Imagery group [%s] does not exist", group);
        return EXIT_FAILURE;
    }

    char location[1024]{}, mapset[1024]{};
    if (!I_get_target(group, location, mapset))
    {
        G_strncpy(location, G_location(), sizeof(location) - 1);
        G_strncpy(mapset, G_mapset(), sizeof(mapset) - 1);
    }
    G_create_alt_env();
    const bool selected = ask_target(group, location, mapset);
    G_switch_env();
    if (!selected)
        return EXIT_SUCCESS;
    if (I_put_target(group, location, mapset) <= 0)
    {
        G_warning("Cannot store target location for group [%s]", group);
        return EXIT_FAILURE;
    }
    fprintf(stderr, "Group [%s] targeted for location [%s], mapset [%s]\n", group, location, mapset);
    return EXIT_SUCCESS;
}
