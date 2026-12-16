#include <set>
#include "externs.h"
#include "local_proto.h"

int set_mapset_path(const std::vector<std::size_t> &choices)
{
    std::set<std::size_t> included;
    std::vector<std::string> names;
    /* Keep the first occurrence of each mapset selected in the menu. */
    for (std::size_t choice : choices)
        if (included.insert(choice).second)
            names.push_back(mapset_name[choice]);

    if (write_mapset_path(names) != 0)
        return -1;

    fprintf(stdout, "\nMapset search list set to\n ");
    return display_mapset_path(0);
}
