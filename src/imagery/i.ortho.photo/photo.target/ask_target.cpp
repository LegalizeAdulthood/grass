#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "gis.h"
#include "vask.h"
#include "local_proto.h"

namespace
{
namespace fs = std::filesystem;

std::vector<std::string> directories(const fs::path &root)
{
    std::vector<std::string> names;
    std::error_code error;
    for (const fs::directory_entry &directory : fs::directory_iterator(root, error))
        if (directory.is_directory(error) && !error)
            names.push_back(directory.path().filename().string());
    std::sort(names.begin(), names.end());
    return names;
}

void list_locations()
{
    fprintf(stderr, "\nKnown locations:\n");
    const fs::path root(G_gisdbase());
    for (const std::string &location : directories(root))
        if (fs::exists(root / location / "PERMANENT/DEFAULT_WIND"))
            fprintf(stderr, "%s\n", location.c_str());
}

void list_mapsets(const char *location)
{
    const fs::path root = fs::path(G_gisdbase()) / location;
    fprintf(stderr, "\nAvailable mapsets in %s:\n", location);
    for (std::string name : directories(root))
        if (fs::exists(root / name / "WIND"))
            fprintf(stderr, "%s%s\n", G_mapset_permissions(name.data()) == 1 ? "(+) " : "    ",
                    name.c_str());
    fprintf(stderr, "Writable mapsets are marked with (+)\n");
}
}

bool ask_target(const char *group, char *location, char *mapset)
{
    const std::string source_location = G_location();
    const std::string source_mapset = G_mapset();
    std::string previous_location = location, previous_mapset = mapset;
    while (true)
    {
        /* Restore the last selections after a directory listing. */
        if (strcmp(location, "list") == 0)
            strcpy(location, previous_location.c_str());
        if (strcmp(mapset, "list") == 0)
            strcpy(mapset, previous_mapset.c_str());

        char title[80], location_text[80], mapset_text[80];
        snprintf(title, sizeof(title), "Select the target LOCATION and MAPSET for group <%s>", group);
        snprintf(location_text, sizeof(location_text), "CURRENT LOCATION: %s", source_location.c_str());
        snprintf(mapset_text, sizeof(mapset_text), "CURRENT MAPSET:   %s", source_mapset.c_str());
        V_clear();
        V_line(1, title);
        V_line(4, location_text);
        V_line(5, mapset_text);
        V_line(9, "TARGET LOCATION:");
        V_line(10, "TARGET MAPSET:");
        V_line(12, "Enter list to see locations or mapsets.");
        V_ques(location, 's', 9, 18, 20);
        V_ques(mapset, 's', 10, 18, 20);
        V_intrpt_ok();
        if (!V_call() || (!*location && !*mapset))
            return false;

        const bool list_location = !*location || strcmp(location, "list") == 0;
        const bool defined_location = !list_location && G_legal_filename(location) > 0 &&
            fs::exists(fs::path(G_gisdbase()) / location / "PERMANENT/DEFAULT_WIND");
        if (!defined_location)
        {
            if (!list_location)
                fprintf(stderr, "\nUnknown location <%s>\n", location);
            list_locations();
        }
        else
        {
            previous_location = location;
            G_setenv_in_memory("LOCATION_NAME", location);
            if (*mapset && strcmp(mapset, "list") != 0 &&
                G_legal_filename(mapset) > 0 && G_mapset_permissions(mapset) == 1)
                return true;
            list_mapsets(location);
        }
        fprintf(stderr, "Hit RETURN -->");
        char reply[1024];
        if (!fgets(reply, sizeof(reply), stdin))
            return false;
    }
}
