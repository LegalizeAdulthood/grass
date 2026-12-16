#ifndef GRASS_ZONAL_FRONTEND_H
#define GRASS_ZONAL_FRONTEND_H

#include <filesystem>
#include <string>
#include <vector>
#include "gis.h"
#include "run_command.h"

inline int run_zonal_frontend(char *argv[], const char *command, bool category_values)
{
    G_gisinit(argv[0]);
    char name[256];

    /* Base map. */
    char base_prompt[] = "Enter base map";
    char *mapset = G_ask_cell_old(base_prompt, name);
    if (!mapset)
        return 0;
    char *qualified = G_fully_qualified_name(name, mapset);
    const std::string base = std::string("base=") + qualified;
    G_free(qualified);

    /* Cover map. */
    char cover_prompt[] = "Enter cover map";
    mapset = G_ask_cell_old(cover_prompt, name);
    if (!mapset)
        return 0;
    qualified = G_fully_qualified_name(name, mapset);
    const std::string cover = std::string("cover=") + qualified;
    G_free(qualified);

    bool use_category_values = false;
    if (category_values) {
        std::string prompt = std::string("Are the values to be looked up from the category file for ") +
                             name + "? ";
        use_category_values = G_yes(prompt.data(), -1);
    }

    /* Output map. */
    char output_prompt[] = "Enter name for the output map";
    if (!G_ask_cell_new(output_prompt, name))
        return 0;

    /* Run the command-line version. */
    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_ZONAL_DIRECTORY;
    const std::string program = (directory / (std::string(command) +
        GRASS_EXECUTABLE_SUFFIX)).string();
    std::vector<std::string> arguments{program, base, cover, std::string("output=") + name};
    if (use_category_values)
        arguments.emplace_back("-c");
    if (run_command(program, arguments) != 0)
        G_fatal_error("Error running %s", command);
    return 0;
}

#endif
