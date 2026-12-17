#include <algorithm>
#include <cstdio>
#include <cstring>

#include "imagery.h"
#include "local_proto.h"
#include "vask.h"

bool ask_subgroup_files(const char *subgroup, Ref *source, Ref *dest)
{
    constexpr int page_size = 10;
    char instructions[120];
    snprintf(instructions, sizeof(instructions), "Mark an 'x' by rasters for subgroup [%s]", subgroup);
    for (int first = 0; first < source->nfiles; first += page_size)
    {
        const int count = std::min(page_size, source->nfiles - first);
        char selected[page_size][3]{};
        char labels[page_size][120]{};
        V_clear();
        V_line(0, instructions);
        if (first + count < source->nfiles)
            V_line(1, "More rasters on the next page");
        for (int index = 0; index < count; index++)
        {
            Ref_Files &raster = source->file[first + index];
            const bool exists = G_find_cell(raster.name, raster.mapset) != nullptr;
            snprintf(labels[index], sizeof(labels[index]), "%s in %s%s",
                     raster.name, raster.mapset, exists ? "" : " (raster does not exist)");
            V_const(labels[index], 's', index + 3, 3, 70);
            if (exists)
                V_ques(selected[index], 's', index + 3, 0, 2);
        }

        char stop[4]{};
        V_line(count + 6, "Enter 'end' to finish marking rasters:");
        V_ques(stop, 's', count + 6, 39, 3);
        V_intrpt_ok();
        if (!V_call())
            return false;

        for (int index = 0; index < count; index++)
            if (selected[index][0])
                I_add_file_to_group_ref(source->file[first + index].name,
                                        source->file[first + index].mapset, dest);
        if (strcmp(stop, "end") == 0)
            break;
    }
    return true;
}
