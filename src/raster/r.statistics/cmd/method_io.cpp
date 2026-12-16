#include "gis.h"
#include "method.h"
#include "../../private/zonal_reclass.h"

const char *statistics_executable;

FILE *open_method_stats(const char *base, const char *cover, const char *flags,
                        std::string &temporary_path)
{
    char *filename = G_tempfile();
    temporary_path.assign(filename);
    G_free(filename);
    const std::filesystem::path directory =
        std::filesystem::path(statistics_executable).parent_path();
    const std::string program = (directory / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
    const std::string input = std::string("input=") + base + ',' + cover;
    if (run_command(program, {program, flags, input, "fs=space",
                              "output=" + temporary_path}) != 0) {
        std::remove(temporary_path.c_str());
        G_fatal_error("Error running r.stats");
    }
    FILE *source = fopen(temporary_path.c_str(), "r");
    if (!source) {
        std::remove(temporary_path.c_str());
        G_fatal_error("Unable to read zonal statistics");
    }
    return source;
}

void close_method_stats(FILE *source, const std::string &temporary_path)
{
    const bool complete = !ferror(source);
    fclose(source);
    std::remove(temporary_path.c_str());
    if (!complete)
        G_fatal_error("Unable to complete zonal statistics");
}

int apply_method_rules(FILE *rules, char *base, char *output)
{
    char any_mapset[] = "";
    char *mapset = G_find_cell2(base, any_mapset);
    if (!mapset)
        G_fatal_error("Unable to read base raster <%s>", base);
    const int status = apply_zonal_reclass(rules, base, mapset, output);
    return status;
}
