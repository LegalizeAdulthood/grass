#include <cstdio>
#include <cstdlib>
#include <memory>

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
    Ref group_ref{};
    I_init_group_ref(&group_ref);
    const std::unique_ptr<Ref, decltype(&I_free_group_ref)> reference(&group_ref, I_free_group_ref);
    if (G_legal_filename(group) < 0 ||
        I_get_group_ref(group, &group_ref) <= 0 || group_ref.nfiles == 0)
    {
        G_warning("Imagery group [%s] has no rasters for a subgroup", group);
        return EXIT_FAILURE;
    }

    char title[240], spacer[] = "", instruction[] = "Please enter the subgroup to be created";
    snprintf(title, sizeof(title), "LOCATION: %s    GROUP: %s    MAPSET: %s",
             G_location(), group, G_mapset());
    char *info[] = {title, spacer, instruction, nullptr};
    char subgroup[1024];
    char exit_text[] = "";
    if (!I_vask_subgroup_new(info, group, subgroup, 0, exit_text))
        return EXIT_SUCCESS;
    if (G_legal_filename(subgroup) < 0)
    {
        G_warning("Invalid imagery subgroup name");
        return EXIT_FAILURE;
    }

    return make_subgroup(group, subgroup, &group_ref);
}
