#include <cstdlib>
#include <memory>
#include <set>
#include <stdexcept>

#include "rectification.h"
#include "crs.h"

namespace
{
std::vector<int> selected_rasters(const Ref &group, const Option *option, bool all)
{
    std::set<int> selected;
    if (all || !option->answers)
    {
        for (int index = 0; index < group.nfiles; index++)
            selected.insert(index);
    }
    else
    {
        for (char **input = option->answers; *input; ++input)
        {
            bool found = false;
            const std::string query(*input);
            for (int index = 0; index < group.nfiles; index++)
            {
                const Ref_Files &entry = group.file[index];
                if (query == entry.name || query == std::string(entry.name) + "@" + entry.mapset)
                {
                    selected.insert(index);
                    found = true;
                }
            }
            if (!found)
                throw std::runtime_error("Raster is not in the imagery group: " + query);
        }
    }
    return {selected.begin(), selected.end()};
}

}
int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Rectify imagery rasters using a coordinate transformation from control points";

    Option *group = G_define_option();
    group->key = "group";
    group->type = TYPE_STRING;
    group->required = YES;
    group->gisprompt = "old,group,group";
    group->description = "Imagery group";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->multiple = YES;
    input->gisprompt = "old,cell,raster";
    input->description = "Input rasters";

    Option *extension = G_define_option();
    extension->key = "extension";
    extension->type = TYPE_STRING;
    extension->required = YES;
    extension->description = "Extension appended to each output raster name";

    Option *order = G_define_option();
    order->key = "order";
    order->type = TYPE_INTEGER;
    order->required = YES;
    order->options = "1-3";
    order->description = "Rectification polynomial order";

    Flag *current = G_define_flag();
    current->key = 'c';
    current->description = "Use the current region in the target mapset";

    Flag *all = G_define_flag();
    all->key = 'a';
    all->description = "Rectify all rasters in the imagery group";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    try
    {
        const int degree = std::atoi(order->answer);
        if (G_legal_filename(group->answer) != 1 || *extension->answer == '\0' ||
            degree < 1 || degree > MAXORDER)
            throw std::runtime_error("Invalid group, extension, or polynomial order");

        Ref imagery{};
        I_init_group_ref(&imagery);
        const std::unique_ptr<Ref, decltype(&I_free_group_ref)> reference(&imagery, I_free_group_ref);
        if (I_get_group_ref(group->answer, &imagery) <= 0 || imagery.nfiles == 0)
            throw std::runtime_error("Imagery group has no input rasters");

        const std::vector<int> selected = selected_rasters(imagery, input, all->answer);
        if (selected.empty())
            throw std::runtime_error("No input rasters to rectify");
        std::set<std::string> names;
        std::vector<RectificationOutput> outputs;
        for (const int index : selected)
        {
            const std::string name = std::string(imagery.file[index].name) + extension->answer;
            if (!names.insert(name).second)
                throw std::runtime_error("Multiple source rasters would have the same output: " + name);
            outputs.push_back({index, name});
        }
        TargetLocation target(group->answer);
        rectify_group(target, group->answer, degree, imagery, outputs, current->answer);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
