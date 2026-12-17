#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <stdexcept>

#include "rectification_menu.h"

static std::string response(const std::string &prompt)
{
    std::cerr << prompt << std::flush;
    std::string answer;
    if (!std::getline(std::cin, answer))
        throw std::runtime_error("Rectification selection ended before completion");
    G_strip(answer.data());
    answer.resize(std::char_traits<char>::length(answer.c_str()));
    return answer;
}

int choose_rectification_number(const std::string &prompt, int maximum)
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

std::vector<RectificationOutput> choose_rectification_rasters(const Ref &imagery, TargetLocation &target)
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

bool edit_rectification_region(Cell_head &window)
{
    if (ask_window(&window) != 0)
        throw std::runtime_error("Cannot set the target region");
    char save[] = "Save this as the current region in the target location?";
    return G_yes(save, 0) != 0;
}
