/**********************************************************************
 *
 *   char *
 *   G_location_path()
 *
 *   returns pointer to the full path name to the current location
 *
 *   note:
 *      exits with message if path not accessible to user
 **********************************************************************
 *
 *   char *
 *   G_location()
 *
 *   returns:    pointer to string containing the one word location
 *               name.
 **********************************************************************/

#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"


/*!
 * \brief current location directory
 *
 * Returns the
 * full UNIX path name of the current database location. For example, if the user
 * is working in location <i>spearfish</i> in the <i>/usr/grass5/data</i>
 * database directory, this routine will return a string which looks like
 * <i>/home/user/grassdata/spearfish</i>.
 *
 *  \param void
 *  \return char * 
 */

char *
G_location_path(void)
{
    const std::string path = gis_location_path();
    if (!gis_path_exists(path.c_str()))
        G_fatal_error(_("LOCATION  << %s >>  not available"), path.c_str());

    return G_store(path.c_str());
}


/*!
 * \brief current location name
 *
 * Returns the name of
 * the current database location. This routine should be used by modules that
 * need to display the current location to the user. See Locations for
 * an explanation of locations.
 *
 *  \param void
 *  \return char * 
 */

char *
G_location(void)
{
    return G_getenv ("LOCATION_NAME");
}

char *G_internal_location_path(void)
{
    return G_store(gis_location_path().c_str());
}

std::string gis_location_path()
{
    const char *name = G_location();
    const char *base = G_gisdbase();
    return std::string(base) + "/" + name;
}
