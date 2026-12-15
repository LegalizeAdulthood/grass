#include <algorithm>
#include <stdio.h>
#include <vector>

#include "local_proto.h"

static std::vector<std::string> read_painters(void)
{
    std::vector<std::string> painters;
    std::error_code error;
    const std::filesystem::directory_iterator end;
    for (std::filesystem::directory_iterator entry(ps_devices(""), error);
         !error && entry != end; entry.increment(error)) {
        const std::string name = entry->path().filename().string();
        std::error_code file_error;
        if (!name.empty() && name.front() != '.' && entry->is_regular_file(file_error))
            painters.push_back(name);
    }
    std::sort(painters.begin(), painters.end());
    return painters;
}

int list_painters(void)
{
    for (const std::string &painter : read_painters())
        puts(painter.c_str());
    return 0;
}

std::string ls_painters(void)
{
    /* Start with an empty list as in the original fix by
     * jhickey@hpcc.nectec.or.th. */
    std::string list;
    for (const std::string &name : read_painters()) {
        if (!list.empty())
            list += ',';
        list += name;
    }
    return list;
}
