/* updated Oct 1999, Markus Neteler GRASS 5*/
/* @(#)export_vect.c	1.1   03/91 GRASS 4.0 */
/*
*  This program is a top-level menu that runs MAPDEV programs
*  trying to create the exportable files from the 'digit' database.
*
*  Programs used by this program:
*      v.out.ascii, v.out.dlg.scs, v.out.gef, v.out.arc, and v.out.dxf
*
*  Data files used by this program:
*      binary vector,  dig_att
*
*  Note: all the programs that this calls must exit with a zero value on
*  successful completion and a true value on error.
*/


#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

#include "vector_interchange.h"

namespace {

int export_ascii(const char *map, const char *name, const char *mapset)
{
    const int status = run_vector_interchange("v.out.ascii",
        {std::string("input=") + map, std::string("output=") + name});
    if (status != 0)
        return status;

    /* Move the ASCII attribute data alongside the exported geometry. */
    namespace fs = std::filesystem;
    const fs::path location(G_location_path());
    const fs::path source = location / mapset / "dig_att" / name;
    const fs::path destination = location / G_mapset() / "dig_ascii" /
         (std::string(name) + ".att");

    std::error_code error;
    if (!fs::copy_file(source, destination, fs::copy_options::overwrite_existing, error)) {
        fprintf(stderr, "Unable to copy vector attributes to <%s>: %s\n",
                destination.string().c_str(), error.message().c_str());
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
        puts("v.export exports GRASS vectors to DLG, ASCII, GEF, ARC, or DXF.");
        return 0;
    }

    puts("\nExports from GRASS Vector Format\n"
         "  1  ASCII DLG\n"
         "  2  ASCII vector\n"
         "  3  SCS GEF\n"
         "  4  ARC/INFO\n"
         "  5  DXF\n");

    std::string choice;
    if (!interchange_reply("Choose a format (1-5, or RETURN to quit): ", choice) ||
        choice.size() != 1 || choice[0] < '1' || choice[0] > '5')
        return 0;

    /* DXF uses an ASCII vector and its attribute file. */
    char name[4096];
    const bool dxf = choice == "5";
    char ascii_element[] = "dig_ascii";
    char vector_element[] = "dig";
    const char *mapset = G_ask_old("Vector to export", name,
        dxf ? ascii_element : vector_element, dxf ? "ASCII vector" : "binary vector");
    if (!mapset)
        return 0;
    const std::string selected = std::string(name) + "@" + mapset;

    if (choice == "2")
        return export_ascii(selected.c_str(), name, mapset);

    if (choice == "1" || choice == "3") {
        const bool dlg = choice == "1";
        char output[4096];
        char dlg_element[] = "dlg";
        char gef_element[] = "gef";
        if (!G_ask_any("Output file", output, dlg ? dlg_element : gef_element,
                       dlg ? "ASCII DLG" : "SCS GEF", 1))
            return 0;
        return run_vector_interchange(dlg ? "v.out.dlg.scs" : "v.out.gef",
                                      {"input=" + selected, std::string("output=") + output});
    }

    std::string output;
    if (dxf) {
        if (!interchange_reply("Output DXF file: ", output))
            return 0;
        return run_vector_interchange("v.out.dxf", {"input=" + selected, "output=" + output});
    }

    std::string coverage;
    if (!interchange_reply("Coverage type (polygon or line): ", coverage))
        return 0;
    if (coverage != "polygon" && coverage != "line") {
        fputs("Coverage type must be polygon or line.\n", stderr);
        return 1;
    }
    if (!interchange_reply("ARC output file prefix: ", output))
        return 0;
    return run_vector_interchange("v.out.arc",
                                  {"vect=" + selected, "type=" + coverage, "arc_prefix=" + output});
}
