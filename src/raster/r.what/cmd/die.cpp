#include "gis.h"
#include "local_proto.h"

void die(const char *message, const char *detail)
{
    G_fatal_error("%s: %s %s", G_program_name(), message, detail);
}
