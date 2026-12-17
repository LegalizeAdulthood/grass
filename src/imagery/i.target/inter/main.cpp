/* Interactive target selection originated at CERL. */
#include <cstdlib>
#include <filesystem>
#include <string>

#include "imagery.h"
#include "run_command.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char prompt[] = "Enter group that needs a target";
    char group[1024];
    if (!I_ask_group_old(prompt, group))
        return EXIT_SUCCESS;

    const std::string program = (std::filesystem::path(G_gisbase()) / "etc/imagery" /
                                 ("photo.target" GRASS_EXECUTABLE_SUFFIX)).string();
    const int status = run_command(program, {program, group});
    if (status < 0)
    {
        G_warning("Cannot run the imagery target form");
        return EXIT_FAILURE;
    }
    return status;
}
