#include <cstdio>
#include <cstdlib>
#include <memory>

#include "imagery.h"
#include "local_proto.h"

int make_subgroup(char *group, char *subgroup, Ref *source)
{
    while (true)
    {
        Ref selected{};
        I_init_group_ref(&selected);
        const std::unique_ptr<Ref, decltype(&I_free_group_ref)> members(&selected, I_free_group_ref);
        if (!ask_subgroup_files(subgroup, source, &selected))
            return EXIT_SUCCESS;
        if (selected.nfiles == 0)
        {
            G_warning("No rasters selected for subgroup [%s]", subgroup);
            return EXIT_FAILURE;
        }

        fprintf(stderr, "Subgroup [%s] references the following rasters\n", subgroup);
        for (int index = 0; index < selected.nfiles; index++)
            fprintf(stderr, "  %s in %s\n", selected.file[index].name, selected.file[index].mapset);
        char confirmation[] = "Look ok? ";
        if (!G_yes(confirmation, -1))
            continue;
        if (!I_put_subgroup_ref(group, subgroup, &selected))
        {
            G_warning("Cannot save imagery subgroup [%s]", subgroup);
            return EXIT_FAILURE;
        }
        fprintf(stderr, "Subgroup [%s] created\n", subgroup);
        return EXIT_SUCCESS;
    }
}
