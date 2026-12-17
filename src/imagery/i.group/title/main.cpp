#include <cstdio>
#include <cstdlib>

#include "vask.h"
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
    if (G_legal_filename(group) < 0 || !I_find_group(group))
    {
        G_warning("Imagery group [%s] does not exist", group);
        return EXIT_FAILURE;
    }

    char location_title[1024], title[79]{};
    snprintf(location_title, sizeof(location_title),
             "LOCATION: %s  MAPSET: %s  GROUP: %s",
             G_location(), G_mapset(), group);
    I_get_group_title(group, title, sizeof(title));

    V_clear();
    V_line(1, location_title);
    V_line(4, "TITLE:");
    V_ques(title, 's', 5, 0, sizeof(title) - 1);
    while (true)
    {
        V_intrpt_ok();
        if (!V_call())
            return EXIT_SUCCESS;
        G_strip(title);
        fprintf(stderr, "%s\n---------------------------------------\n", title);
        char confirmation[] = "Look ok? ";
        if (G_yes(confirmation, 0))
            break;
    }

    if (I_put_group_title(group, title) <= 0)
    {
        G_warning("Cannot write the imagery group title");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
