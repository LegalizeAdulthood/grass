#include "gis.h"
#include "local_proto.h"
std::filesystem::path ps_devices(const char *name)
{
    return std::filesystem::path(G_gisbase()) / "etc" / "paint" / "ps.devices" / name;
}
