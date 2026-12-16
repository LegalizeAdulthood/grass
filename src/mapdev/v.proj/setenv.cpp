#include "gis.h"
#include "vector_projection.h"

SourceVectorEnvironment::SourceVectorEnvironment(const std::string &database,
                                                 const std::string &location,
                                                 const std::string &mapset)
{
    /* Keep the current location in the alternate GIS environment slot. */
    G_create_alt_env();
    G_setenv_in_memory("GISDBASE", database.c_str());
    G_setenv_in_memory("LOCATION_NAME", location.c_str());
    G_setenv_in_memory("MAPSET", mapset.c_str());
}

SourceVectorEnvironment::~SourceVectorEnvironment()
{
    G_switch_env();
}
