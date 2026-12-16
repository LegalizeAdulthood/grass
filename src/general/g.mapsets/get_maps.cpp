#include <algorithm>
#include <filesystem>
#include <system_error>
#include "externs.h"
#include "gis.h"
#include "local_proto.h"

int get_available_mapsets()
{
    namespace fs = std::filesystem;
    std::error_code error;
    const fs::path location(G_location_path());
    mapset_name.clear();
    const fs::directory_iterator end;
    for (fs::directory_iterator entry(location, error); !error && entry != end;
         entry.increment(error))
    {
        std::string name = entry->path().filename().string();
        if (entry->is_directory(error) && !name.empty() && name.front() != '.' &&
            G_mapset_permissions(name.data()) >= 0)
            mapset_name.push_back(name);
    }
    if (error)
    {
        G_warning("Cannot read the mapsets in <%s>", location.string().c_str());
        return -1;
    }
    std::sort(mapset_name.begin(), mapset_name.end());
    return 0;
}
