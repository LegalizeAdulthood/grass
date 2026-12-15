/**********************************************************************
 *  char *
 *  G_file_name (path, element, name, maps)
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

#include <gis/implementation.h>
#include <config.h>
#include <cstring>
#include "gis.h"
#include <gis/gis_paths.h>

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

char *G_file_name(char *path, char *element, char *name, char *mapset)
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

std::FILE *gis_open_mapset_file(const char *element, const char *name,
                               const char *mapset, const char *mode)
{
    if (!name)
        return nullptr;

    std::string filename(name);
    std::string owner = mapset && *mapset ? mapset : G_mapset();
    if (const char *separator = gis_mapset_separator(name))
    {
        if (owner != separator + 1)
        {
            fprintf(stderr, "G_open(r): mapset (%s) doesn't match xmapset (%s)\n",
                    owner.c_str(), separator + 1);
            return nullptr;
        }
        filename.resize(separator - name);
    }
    if (G_legal_filename(filename.data()) == -1 || G_legal_filename(owner.data()) == -1)
        return nullptr;

    const std::string path = gis_file_path(element, filename.c_str(), owner.c_str());
    return fopen(path.c_str(), mode);
}

std::FILE *gis_create_mapset_file(const char *element, const char *name,
                                 const char *mode)
{
    if (!name)
        return nullptr;

    const char *mapset = G_mapset();
    std::string filename(name);
    if (const char *separator = gis_mapset_separator(name))
    {
        if (strcmp(mapset, separator + 1) != 0)
        {
            fprintf(stderr, "G_open(w): xmapset (%s) != G_mapset() (%s)\n",
                    separator + 1, mapset);
            return nullptr;
        }
        filename.resize(separator - name);
    }
    if (G_legal_filename(filename.data()) == -1)
        return nullptr;

    if (element && *element)
    {
        std::string directory(element);
        G_make_mapset_element(directory.data());
    }

    const std::string path = gis_file_path(element, filename.c_str(), mapset);
    return fopen(path.c_str(), mode);
}
