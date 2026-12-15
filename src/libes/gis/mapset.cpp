/**********************************************************************
 *
 *   char *
 *   G_mapset()
 *
 *   returns:    pointer to string containing the one word mapset
 *               name.
 *               NULL if user does not have access to mapset.
 *
 **********************************************************************/

#include <gis/implementation.h>
#include <string>
#include <stdlib.h>
#include "gis.h"
#include "glocale.h"


/*!
 * \brief current mapset name
 *
 * Returns the name of the
 * current mapset in the current location. This routine is often used when
 * accessing files in the current mapset. See Mapsets for an
 * explanation of mapsets.
 *
 *  \param void
 *  \return char * 
 */

char *
G_mapset(void)
{
    static std::string mapset;
    const char *current = G_internal_mapset();
    if (!current)
        G_fatal_error(_("MAPSET is not set"));

    if (mapset == current)
        return mapset.data();

    mapset = current;
    switch (G_mapset_permissions(mapset.data()))
    {
    case 0:
    case 1:
        return mapset.data();
    /*
    case 0:
	    sprintf(msg,"MAPSET %s - permission denied", mapset);
	    break;
    */
    default:
        G_fatal_error(_("MAPSET %s not found"), mapset.c_str());
    }
    exit(-1);
}

char *
G_internal_mapset(void)
{
    return G_getenv_optional("MAPSET");
}
