/*********************************************************
 * G__make_mapset_element (element)
 *     char *element           element to be created in mapset
 *
 * make the specified element in the current mapset
 * will check for the existence of the element and
 * do nothing if it is found so this routine
 * can be called even if the element already exists
 ********************************************************/

#include <config.h>
#include <filesystem>
#include "gis.h"
#include "gis_paths.h"
#include "glocale.h"

#ifdef HAVE_STAT_UID
#include <sys/stat.h>
#include <unistd.h>
#endif

int G__make_mapset_element(char *element)
{
    if (!*element)
        return 0;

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

    std::string path = gis_file_path(nullptr, nullptr, G_mapset());
/* add trailing slash if missing */
    if (path.back() != '/')
        path += '/';
    path += element;

/* create the element path one directory at a time */
/* MOD shapiro 16apr91 */
    if (!gis_path_exists(path.c_str()))
    {
        std::error_code error;
        std::filesystem::create_directories(path, error);
        if (error && !gis_path_exists(path.c_str()))
            G_fatal_error(_("can't make mapset element %s (%s)"), element, path.c_str());
    }
/* end MOD */
    return 1;
}

/****************************************************************
* G__mapset_permissions (mapset)
*
* returns: 1 mapset exists, and user has permission
*          0 mapset exists, BUT user denied permission
*         -1 mapset does not exist
****************************************************************/
int G__mapset_permissions(char *mapset)
{
    const std::string path = gis_file_path(nullptr, nullptr, mapset);
#ifdef HAVE_STAT_UID
    struct stat info;
    if (stat(path.c_str(), &info) != 0)
        return -1;

    return info.st_uid == getuid() && info.st_uid == geteuid();
#else
    return gis_path_exists(path.c_str()) ? 1 : -1;
#endif
}
