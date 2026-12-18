#pragma once

#include "gis.h"
#include "run_command.h"

#include <initializer_list>
#include <string>
#include <vector>

inline std::string staged_command(const char *name)
{
    return grass_command_path(G_gisbase(), name);
}

inline void run_display_command(const char *name,
                                std::initializer_list<std::string> arguments = {})
{
    const std::string command = staged_command(name);
    std::vector<std::string> argv{command};
    argv.insert(argv.end(), arguments.begin(), arguments.end());
    if (run_command(command, argv) != 0)
        G_fatal_error("Unable to run <%s>", command.c_str());
}
