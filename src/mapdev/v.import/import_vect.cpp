
/*
*  This program is a top-level menu that runs a multitude of MAPDEV programs
*  trying to create the files necessary to for the 'digit' program.
*
*  Programs used by this program:
*      v.in.dlg, v.in.ascii, and v.support
*
*      dlg.to.dig also forces all unlabeled Area lines to Line lines.
*
*  Data files used by this program:
*      ascii dlg,  ascii vector,  binary vector,  dig_att
*
*  Note: all the programs that this calls must exit with a zero value on
*  successful completion and a true value on error.
*/


#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "vector_interchange.h"

namespace {

/* Ask whether the source map uses the location's units. */
bool confirm_units(char *name)
{
    if (G_find_file("dig", name, G_mapset()))
        return true;
    if (G_projection() == PROJECTION_XY)
        return G_yes("Mapset units are undefined. Continue? ", 1) != 0;

    const std::string prompt = std::string("Is this map in ") +
        G_database_projection_name() + " " + G_database_unit_name(1) + "?";
    return G_yes(prompt.c_str(), 1) != 0;
}

int import_dlg(const std::string &selected, const char *name)
{
    puts("During conversion, choose whether areas take precedence over lines.");
    const bool force_areas = G_yes("Give precedence to areas? ", 1) != 0;
    std::vector<std::string> args = {"input=" + selected, std::string("output=") + name};
    /* Unlabelled areas use lines if requested. */
    if (!force_areas)
        args.push_back("-l");

    if (G_yes("Create a multiple attribute file? ", 1)) {
        std::string output;
        if (!interchange_reply("Multiple attribute filename: ", output))
            return 1;
        std::string base;
        if (!interchange_reply("Base for multiple attributes (0): ", base))
            base = "0";
        args.push_back("matt=" + output);
        args.push_back("base=" + base);
    }
    return run_vector_interchange("v.in.dlg", std::move(args));
}

int import_ascii(const std::string &selected, const char *name, const char *mapset)
{
    const int status = run_vector_interchange("v.in.ascii",
        {"input=" + selected, std::string("output=") + name});
    if (status != 0)
        return status;

    /* Restore the attribute file packaged by the vector export menu. */
    namespace fs = std::filesystem;
    const fs::path location(G_location_path());
    const fs::path source = location / mapset / "dig_ascii" / (std::string(name) + ".att");
    std::error_code error;
    if (!fs::exists(source, error) && !error)
        return 0;

    G_make_mapset_element("dig_att");
    const fs::path destination = location / G_mapset() / "dig_att" / name;
    if (!fs::copy_file(source, destination, fs::copy_options::overwrite_existing, error)) {
        fprintf(stderr, "Unable to restore vector attributes from <%s>: %s\n",
                source.string().c_str(), error.message().c_str());
        return 1;
    }
    return 0;
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    if (argc > 1 && (std::strcmp(argv[1], "help") == 0 ||
                     std::strcmp(argv[1], "--help") == 0)) {
        puts("v.import imports DLG or ASCII vectors or builds support for an existing vector.");
        return 0;
    }

    puts("\nImports to GRASS Vector Format and Creates Support Files\n"
         "  1  ASCII DLG\n"
         "  2  ASCII vector\n"
         "  3  Build support for a binary vector\n");

    std::string choice;
    if (!interchange_reply("Choose an operation (1-3, or RETURN to quit): ", choice) ||
        choice.size() != 1 || choice[0] < '1' || choice[0] > '3')
        return 0;

    const bool dlg = choice == "1";
    const bool ascii = choice == "2";
    char name[4096];
    char dlg_element[] = "dlg";
    char ascii_element[] = "dig_ascii";
    char vector_element[] = "dig";
    const char *mapset = G_ask_old("Input file", name,
                                  dlg ? dlg_element : ascii ? ascii_element : vector_element,
                                  dlg ? "ASCII DLG" : ascii ? "ASCII vector" : "binary vector");
    if (!mapset)
        return 0;
    const std::string source_mapset = mapset;
    if (!confirm_units(name))
        return 1;

    const std::string selected = std::string(name) + "@" + source_mapset;
    int status = 0;
    if (dlg)
        status = import_dlg(selected, name);
    else if (ascii)
        status = import_ascii(selected, name, source_mapset.c_str());
    else if (source_mapset != G_mapset()) {
        fprintf(stderr, "Support files can only be built for vectors in the current mapset.\n");
        return 1;
    }
    if (status != 0)
        return status;

    /* v.support -s snaps nodes using the existing default threshold. */
    std::vector<std::string> support = {std::string("map=") + name};
    if (G_yes("Snap nearby nodes within the default threshold? ", 0))
        support.push_back("-s");
    return run_vector_interchange("v.support", std::move(support));
}
