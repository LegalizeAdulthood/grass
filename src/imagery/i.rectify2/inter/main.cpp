#include <cstdio>
#include <cstdlib>
#include <memory>
#include <stdexcept>

#include "crs.h"
#include "rectification_menu.h"


int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char group[1024];
    char prompt[] = "Enter the imagery group containing files to rectify";
    if (!I_ask_group_old(prompt, group))
        return EXIT_SUCCESS;

    try
    {
        Ref imagery{};
        I_init_group_ref(&imagery);
        const std::unique_ptr<Ref, decltype(&I_free_group_ref)> reference(&imagery, I_free_group_ref);
        if (I_get_group_ref(group, &imagery) <= 0 || imagery.nfiles == 0)
            throw std::runtime_error("Imagery group has no rasters");

        const int order = choose_rectification_number("Order of the transformation (1-3): ", MAXORDER);
        TargetLocation target(group);
        const std::vector<RectificationOutput> outputs = choose_rectification_rasters(imagery, target);
        if (outputs.empty())
            return EXIT_SUCCESS;
        const int choice = choose_rectification_number(
            "1. Use the current target region\n"
            "2. Derive and edit the smallest region covering a reference image\n> ", 2);
        int base = -1;
        if (choice == 2)
        {
            for (std::size_t index = 0; index < outputs.size(); index++)
            {
                const Ref_Files &item = imagery.file[outputs[index].raster];
                fprintf(stderr, "%zu. %s@%s\n", index + 1, item.name, item.mapset);
            }
            base = outputs[choose_rectification_number("Select the reference image: ", static_cast<int>(outputs.size())) - 1].raster;
        }
        rectify_group(target, group, order, imagery, outputs, choice == 1, base, edit_rectification_region);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
