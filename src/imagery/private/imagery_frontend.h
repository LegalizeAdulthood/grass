#ifndef GRASS_IMAGERY_FRONTEND_H
#define GRASS_IMAGERY_FRONTEND_H

#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "imagery.h"
#include "run_command.h"

inline int run_imagery_command(const char *name, const std::vector<std::string> &options)
{
    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_IMAGERY_COMMAND_DIRECTORY;
    const std::string program = (directory /
        (std::string(name) + GRASS_EXECUTABLE_SUFFIX)).string();
    std::vector<std::string> arguments{program};
    arguments.insert(arguments.end(), options.begin(), options.end());
    const int status = run_command(program, arguments);
    if (status < 0)
    {
        G_warning("Cannot run %s", name);
        return 1;
    }
    return status;
}

using AskImagerySignature = int (*)(char *prompt, char *group, char *subgroup, char *name);

inline int run_training_frontend(const char *command, AskImagerySignature ask_signature)
{
    char map[1024], group[1024], subgroup[1024], signature[1024];
    char training_prompt[] = "Enter map with training sites";
    char prompt[] = "";
    char *mapset = G_ask_cell_old(training_prompt, map);
    if (!mapset)
        return 0;

    const std::unique_ptr<char, decltype(&G_free)> name(G_fully_qualified_name(map, mapset), G_free);
    if (!I_ask_group_old(prompt, group))
        return 0;
    if (std::strlen(group) >= 50)
    {
        G_warning("Imagery group name is too long");
        return 1;
    }
    if (!I_ask_subgroup_old(prompt, group, subgroup))
        return 0;
    if (std::strlen(subgroup) >= 50)
    {
        G_warning("Imagery subgroup name is too long");
        return 1;
    }
    if (!ask_signature(prompt, group, subgroup, signature))
        return 0;

    return run_imagery_command(command, {std::string("trainingmap=") + name.get(),
                                         std::string("group=") + group,
                                         std::string("subgroup=") + subgroup,
                                         std::string("signaturefile=") + signature});
}

#endif
