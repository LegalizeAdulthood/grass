#include <string>
#include "local_proto.h"

char *spheroid_list(void)
{
    std::string result;
    for (int n = 0; char *name = G_ellipsoid_name(n); ++n) {
        if (!result.empty())
            result += ',';
        result += name;
    }
    return G_store(result.c_str());
}
