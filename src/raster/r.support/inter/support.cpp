#include <filesystem>
#include <string>
#include <vector>
#include "gis.h"
#include "local_proto.h"
#include "../histogram.h"
#include "run_command.h"

static bool edit(const char *helper, char *name, bool header = false)
{
    const std::filesystem::path directory = std::filesystem::path(G_gisbase()) / "etc";
    const std::string program = (directory / (std::string(helper) + GRASS_EXECUTABLE_SUFFIX)).string();
    std::vector<std::string> arguments{program};
    if (header)
        arguments.emplace_back("-");
    arguments.emplace_back(name);

    G_clear_screen();
    if (run_command(program, arguments) != 0) {
        G_warning("Editor <%s> failed for raster <%s>", helper, name);
        return false;
    }
    hitreturn();
    G_clear_screen();
    return true;
}

static bool update_null_file(char *name, bool create)
{
    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_COMMAND_DIRECTORY;
    const std::string program = (directory / ("r.null" GRASS_EXECUTABLE_SUFFIX)).string();
    const std::vector<std::string> arguments{
        program, create ? "-c" : "-r", std::string("map=") + name
    };
    return run_command(program, arguments) == 0;
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);

    struct GModule *module = G_define_module();
    module->description =
        "Allows the user to create and/or modify raster map layer support files.";

    char prompt[] = "Enter name of raster file for which you will create/modify support files";
    char name[256];
    if (!G_ask_cell_in_mapset(prompt, name))
        return 0;

    /* Cell header. */
    struct Cell_head cellhd;
    bool cellhd_ok = G_get_cellhd(name, G_mapset(), &cellhd) >= 0;
    char rname[256], rmapset[256];
    const bool is_reclass = G_is_reclass(name, G_mapset(), rname, rmapset) > 0;
    const std::string map = std::string("[") + name + "]";
    int status = 0;
    if (is_reclass)
        fprintf(stdout, "\nNote: [%s] is a reclass of [%s in %s]\n\n", name, rname, rmapset);
    else if (G_yes(("Edit the header for " + map + "? ").c_str(), !cellhd_ok)) {
        if (!edit("modhead", name, true))
            status = 1;
        cellhd_ok = G_get_cellhd(name, G_mapset(), &cellhd) >= 0;
    }
    if (!cellhd_ok) {
        fprintf(stderr, "Can't continue without a valid cell header\n");
        return 1;
    }

    /* Check the histogram and range. */
    if (check_stats(name, false) < 0)
        status = 1;

    /* Category file. */
    if (G_yes(("Edit the category file for " + map + "? ").c_str(), 0) &&
        !edit("modcats", name))
        status = 1;

    /* Color table. */
    if (G_yes(("Create/Update the color table for " + map + "? ").c_str(), 0) &&
        !edit("modcolr", name))
        status = 1;

    /* History file. */
    if (G_yes(("Edit the history file for " + map + "? ").c_str(), 0) &&
        !edit("modhist", name))
        status = 1;

    /* A raster without a bitmap uses zero as the default NULL value. */
    fprintf(stdout, "\nThe null file for [%s] might indicate that some cells contain\n"
                    "no data. If null file for [%s] doesn't exist all zero cells in [%s]\n"
                    "are treated by GRASS application programs as no data.\n",
            name, name, name);
    if (G_yes(("\nDo you want to create/reset null file for " + map + " so that\n"
               "all cell values are considered valid data? ").c_str(), 0)) {
        G_clear_screen();
        if (!update_null_file(name, true))
            status = 1;
        hitreturn();
        G_clear_screen();
    }
    if (G_yes(("\nDo you want to delete null file for " + map + "\n"
               "(all zero cells will then be considered no data)? ").c_str(), 0)) {
        G_clear_screen();
        if (!update_null_file(name, false))
            status = 1;
    }
    return status;
}
