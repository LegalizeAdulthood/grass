#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <set>
#include <stdexcept>

#include "crs.h"
#include "rectification.h"

int ask_window(Cell_head *window);

namespace
{
std::string response(const std::string &prompt)
{
    std::cerr << prompt << std::flush;
    std::string answer;
    if (!std::getline(std::cin, answer))
        throw std::runtime_error("Rectification selection ended before completion");
    G_strip(answer.data());
    answer.resize(std::char_traits<char>::length(answer.c_str()));
    return answer;
}

int choose_number(const std::string &prompt, int maximum)
{
    while (true)
    {
        const std::string reply = response(prompt);
        char *end = nullptr;
        const long answer = std::strtol(reply.c_str(), &end, 10);
        if (end != reply.c_str() && *end == '\0' && answer >= 1 && answer <= maximum)
            return static_cast<int>(answer);
        fprintf(stderr, "Enter a number from 1 to %d\n", maximum);
    }
}

std::vector<RectificationOutput> choose_rasters(const Ref &imagery, TargetLocation &target)
{
    std::set<std::string> names;
    std::vector<RectificationOutput> outputs;
    fprintf(stderr, "Name the output for each raster to rectify. Leave blank to skip.\n");
    for (int index = 0; index < imagery.nfiles; index++)
    {
        Ref_Files &entry = imagery.file[index];
        if (!G_find_cell(entry.name, entry.mapset))
            continue;
        const std::string prompt = std::string(entry.name) + "@" + entry.mapset + ": ";
        while (true)
        {
            std::string answer = response(prompt);
            if (answer.empty())
                break;
            if (answer == "list")
            {
                target.select(true);
                G_list_element("cell", "raster", G_mapset(), nullptr);
                target.select(false);
                continue;
            }
            if (G_legal_filename(answer.data()) != 1 || names.count(answer))
            {
                fprintf(stderr, "Choose a valid, unique output name\n");
                continue;
            }

            target.select(true);
            const bool exists = G_find_cell(answer.data(), G_mapset()) != nullptr;
            target.select(false);
            char overwrite[] = "Overwrite the existing raster?";
            if (exists && !G_yes(overwrite, 0))
                continue;
            names.insert(answer);
            outputs.push_back({index, answer});
            break;
        }
    }
    return outputs;
}

bool edit_region(Cell_head &window)
{
    if (ask_window(&window) != 0)
        throw std::runtime_error("Cannot set the target region");
    char save[] = "Save this as the current region in the target location?";
    return G_yes(save, 0) != 0;
}
}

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

        const int order = choose_number("Order of the transformation (1-3): ", MAXORDER);
        TargetLocation target(group);
        const std::vector<RectificationOutput> outputs = choose_rasters(imagery, target);
        if (outputs.empty())
            return EXIT_SUCCESS;
        const int choice = choose_number(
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
            base = outputs[choose_number("Select the reference image: ", static_cast<int>(outputs.size())) - 1].raster;
        }
        rectify_group(target, group, order, imagery, outputs, choice == 1, base, edit_region);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
