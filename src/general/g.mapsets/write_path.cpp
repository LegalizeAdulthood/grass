#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <system_error>
#include "gis.h"
#include "local_proto.h"

int write_mapset_path(std::vector<std::string> names)
{
    namespace fs = std::filesystem;
    const std::string current(G_mapset());

    /* Keep the current mapset on the search path. */
    if (std::find(names.begin(), names.end(), current) == names.end())
        names.insert(names.begin(), current);

    /* Keep the last occurrence of each mapset, as the command did before. */
    std::set<std::string> seen;
    std::vector<std::string> ordered;
    for (std::vector<std::string>::const_reverse_iterator name = names.crbegin();
         name != names.crend(); ++name)
        if (seen.insert(*name).second)
            ordered.push_back(*name);

    char *temporary = G_tempfile();
    const fs::path staged(temporary);
    G_free(temporary);
    std::ofstream output(staged);
    for (std::vector<std::string>::const_reverse_iterator name = ordered.crbegin();
         output && name != ordered.crend(); ++name)
        output << *name << '\n';
    output.close();

    std::error_code error;
    if (output)
        fs::rename(staged, fs::path(G_location_path()) / current / "SEARCH_PATH", error);
    if (!output || error)
    {
        fs::remove(staged, error);
        G_warning("Cannot write SEARCH_PATH");
        return -1;
    }

    G_reset_mapsets();
    return 0;
}
