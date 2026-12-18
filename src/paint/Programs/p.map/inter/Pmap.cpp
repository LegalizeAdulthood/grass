#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

#include "gis.h"
#include "run_command.h"

int Pmap(char *scriptfile, int background)
{
    if (background && G_fork() > 0)
        return EXIT_SUCCESS;

    const std::string program = grass_command_path(G_gisbase(), "p.map");
    const int status = run_command(program, {program, std::string("input=") + scriptfile});
    std::remove(scriptfile);
    if (status < 0)
    {
        G_warning("Cannot execute the staged p.map command");
        return EXIT_FAILURE;
    }
    return status;
}
