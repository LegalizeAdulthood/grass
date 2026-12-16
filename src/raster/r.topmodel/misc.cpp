#include "local_proto.h"
#include "run_command.h"

#include <string>
#include <vector>

static std::string command_path(const char *name)
{
    return std::string(gisbase) + "/" + GRASS_COMMAND_DIRECTORY +
           "/" + name + GRASS_EXECUTABLE_SUFFIX;
}

static void run(const std::string &program, std::vector<std::string> arguments)
{
    arguments.insert(arguments.begin(), program);
    if (run_command(program, arguments) != 0)
        G_fatal_error("TOPMODEL could not run %s", program.c_str());
}

void gregion(void)
{
    const char *hdmap = flg.input ? (map.belev ? map.belev : map.topidx)
                                  : map.elev;
    if (hdmap)
        run(command_path("g.region"), {std::string("raster=") + hdmap});
}

void depressionless(void)
{
    run(command_path("r.fill.dir"), {
        std::string("input=") + map.elev,
        std::string("elevation=") + map.fill,
        std::string("direction=") + map.dir, "type=grass"
    });
    map.elev = map.fill;
}

void basin_elevation(void)
{
    run(command_path("r.mapcalc"), {
        std::string(map.belev) + " = if(isnull(" + map.basin + "), " +
        map.basin + ", " + map.elev + ")"
    });
}

void top_index(void)
{
    if (map.belev)
        run(command_path("r.topidx"), {
            std::string("input=") + map.belev, std::string("output=") + map.topidx
        });

    if (map.topidx) {
#ifdef GRASS_PERL_EXECUTABLE
        run(GRASS_PERL_EXECUTABLE, {
            std::string(gisbase) + "/scripts/r.avgstats",
            std::string("map=") + map.topidx,
            "nsteps=" + std::to_string(misc.nidxclass),
            "rstats=" + command_path("r.stats"),
            std::string("output=") + file.idxstats
        });
#else
        G_fatal_error("Perl is required to calculate topographic index statistics");
#endif
    }
}
