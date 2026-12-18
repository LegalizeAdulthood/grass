#include "gis.h"
#include "local_proto.h"
#include "run_command.h"

#include <string>

int create_map(char *name, char *polyfile)
{
    const std::string program = grass_command_path(G_gisbase(), "r.in.poly");
    fprintf(stdout, "Creating raster map %s\n", name);
    const int status = run_command(program, {
        program, "rows=512", std::string("input=") + polyfile,
        std::string("output=") + name
    });
    return status < 0 ? 1 : status;
}
