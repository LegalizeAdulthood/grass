#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

#include "gis.h"
#include "run_command.h"
#include "ps_map.h"

int PSmap(const char *scriptfile, const char *output, int background)
{
    if (background && G_fork() > 0)
        return EXIT_SUCCESS;
    const std::string program = (std::filesystem::path(G_gisbase()) /
                                 GRASS_PS_COMMAND_DIRECTORY /
                                 ("ps.map" GRASS_EXECUTABLE_SUFFIX)).string();
    const int status = run_command(program, {program, std::string("input=") + scriptfile,
                                             std::string("output=") + output});
    std::remove(scriptfile);
    if (status < 0)
    {
        G_warning("Cannot execute the staged ps.map command");
        return EXIT_FAILURE;
    }
    return status;
}
