#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "gis.h"
#include "run_command.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);

    const char *configured_wish = std::getenv("GRASS_WISH");
    const std::string wish = configured_wish && *configured_wish ?
        configured_wish : "wish";
    const std::filesystem::path script = std::filesystem::path(G_gisbase()) /
        "etc" / "sdts" / "v.sdts.meta.tcl";

    if (!std::filesystem::is_regular_file(script))
        G_fatal_error("SDTS metadata script not found at <%s>", script.string().c_str());

    std::vector<std::string> args{wish, script.string()};
    for (int index = 1; index < argc; ++index)
        args.emplace_back(argv[index]);
    const int status = run_command(wish, args);
    if (status < 0 || status == 127)
        G_fatal_error("Cannot start Tcl/Tk wish <%s>", wish.c_str());
    return status;
}
