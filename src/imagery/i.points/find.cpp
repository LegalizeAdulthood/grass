#include <filesystem>
#include <string>
#include <vector>

#include "globals.h"
#include "local_proto.h"
#include "run_command.h"

/*
 * Find the raster and vector files in the target location using i.find.
 */
int find_target_files()
{
    const std::string executable =
        (std::filesystem::path(G_gisbase()) / "cmd" /
         ("i.find" GRASS_EXECUTABLE_SUFFIX)).string();
    select_target_env();
    const std::vector<std::string> arguments = {
        executable, G_location(), G_mapset(), "cell", cell_list, "dig", vect_list
    };
    select_current_env();
    const int status = run_command(executable, arguments);
    if (status != 0)
        G_warning("Cannot list maps in the target location");
    return status;
}
