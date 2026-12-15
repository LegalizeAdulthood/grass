/* look for at least one file in the element */
#include <filesystem>
#include "gis.h"

int empty(char *element)
{
    char path[4096];
    char name[] = "";
    G_file_name(path, element, name, G_mapset());
    std::error_code error;
    const std::filesystem::directory_iterator end;
    for (std::filesystem::directory_iterator entry(path, error);
         !error && entry != end; entry.increment(error))
        if (entry->path().filename().string().front() != '.')
            return 0;
    return 1;
}
