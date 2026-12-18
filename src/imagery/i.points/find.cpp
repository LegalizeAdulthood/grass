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
    const std::string executable = grass_command_path(G_gisbase(), "i.find");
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
