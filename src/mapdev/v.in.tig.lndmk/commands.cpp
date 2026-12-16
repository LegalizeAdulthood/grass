#include "gis.h"
#include "globals.h"
#include "run_command.h"

#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;

void run_tiger_basic(const char *selection)
{
    const fs::path base(G_gisbase());
    const std::string name = "v.in.tig.basic" GRASS_EXECUTABLE_SUFFIX;
    const fs::path installed = base / "etc/bin/cmd" / name;
    const fs::path staged = base / GRASS_COMMAND_BUILD_DIRECTORY / name;
    std::error_code error;
    const std::string program = fs::is_regular_file(installed, error)
        ? installed.string()
        : fs::is_regular_file(staged, error) ? staged.string() : name;

    std::vector<std::string> args = {
        program, std::string("t1=") + tiger[1].name,
        std::string("t2=") + tiger[2].name, std::string("out=") + vect_name,
        std::string("tlid=") + selection
    };
    if (proj == PROJECTION_UTM) {
        args.push_back(std::string("spheroid=") + sphere);
        args.push_back("zone=" + std::to_string(zone));
    }
    if (run_command(program, args) != 0)
        G_fatal_error("Cannot import TIGER vectors for <%s>", vect_name);
}

void build_tiger_topology()
{
    const std::string program = (fs::path(G_gisbase()) /
        "etc" / ("v.build" GRASS_EXECUTABLE_SUFFIX)).string();
    if (run_command(program, {program, std::string("map=") + vect_name}) != 0)
        G_fatal_error("Cannot build TIGER vector topology for <%s>", vect_name);
}
