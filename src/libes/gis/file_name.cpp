/**********************************************************************
 *  char *
 *  G__file_name (path, element, name, maps)
 *      char path[]       buffer to hold resultant full path to file.
 *      char *element     database element (eg, "cell", "cellhd", etc)
 *      char *name        name of file to build path to
 *      char *maps        mapset name
 *   
 *      builds full path names to GIS data files
 *
 *  returns:
 *         pointer to 'path'
 *
 *   note:
 *      if name is of the form nnn@ppp then path is set
 *      as if name had been nnn and mapset had been ppp
 *      (mapset parameter itself is ignored in this case)
 *********************************************************************/

#include <config.h>
#include <cstring>
#include "gis.h"
#include "gis_paths.h"

#if defined(HAVE_IO_H)
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

bool gis_path_exists(const char *path)
{
#ifdef HAVE_IO_H
    return _access(path, 0) == 0;
#else
    return access(path, 0) == 0;
#endif
}

std::string gis_file_path(const char *element, const char *name, const char *mapset)
{
    std::string path = gis_location_path();
    path += "/";
    path += mapset && *mapset ? mapset : G_mapset();

    if (element && *element)
    {
        path += "/";
        path += element;
    }

    if (name && *name)
    {
        path += "/";
        path += name;
    }
    return path;
}

char *G__file_name(char *path, char *element, char *name, char *mapset)
{
/*
 * if a name is given, build a file name
 * must split the name into name, mapset if it is
 * in the name@mapset format
 */
    if (const char *separator = gis_mapset_separator(name))
    {
        name[separator - name] = '\0';
        std::strcpy(path, gis_file_path(element, name, separator + 1).c_str());
    }
    else
        std::strcpy(path, gis_file_path(element, name, mapset).c_str());

/*
 * return pointer to users 'path' buffer
 */
    return path;
}
