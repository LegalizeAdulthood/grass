#include "gis.h"
#include "local_proto.h"

void die(const char *name, const char *mapset, const char *message)
{
    G_fatal_error("%s [%s] in [%s]", message, name, mapset);
}
