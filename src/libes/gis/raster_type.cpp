#include <gis/implementation.h>
#include <cstring>
#include "gis.h"
#include <gis/gis_paths.h>
#include <gis/raster_metadata.h>
#include "glocale.h"

static RASTER_MAP_TYPE gis_fp_type(const char *name, const char *mapset);

std::string gis_find_raster_mapset(char *name, char *mapset)
{
    // G_find_cell allocates for a specific mapset and borrows for a search.
    const bool specific = (mapset && *mapset) || gis_mapset_separator(name);
    char *found = G_find_cell(name, mapset);
    if (!found)
    {
        G_warning(_("unable to find [%s] in [%s]"), name ? name : "",
                  mapset ? mapset : "");
        return {};
    }

    std::string owner(found);
    if (specific)
        G_free(found);
    return owner;
}

static bool raster_element_exists(const char *element, const char *name,
                                  const std::string &mapset)
{
    return gis_path_exists(gis_file_path(element, name, mapset.c_str()).c_str());
}

/*!
 * \brief
 *
 * Returns true(1)
 * if raster map <em>name</em> in <em>mapset</em> is a floating-point dataset;
 * false(0) otherwise.
 *
 *  \param name
 *  \param mapset
 *  \return int
 */
int G_raster_map_is_fp(char *name, char *mapset)
{
    const std::string owner = gis_find_raster_mapset(name, mapset);
    if (owner.empty())
        return -1;

    return raster_element_exists("fcell", name, owner) ||
           raster_element_exists("g3dcell", name, owner);
}

RASTER_MAP_TYPE G_raster_map_type(char *name, char *mapset)
/* Determines if the raster map is floating point or integer. Returns
DCELL_TYPE for double maps, FCELL_TYPE for float maps, CELL_TYPE for
integer maps, -1 if error has occured */
{
    std::string owner = gis_find_raster_mapset(name, mapset);
    if (owner.empty())
        return -1;

    return gis_raster_map_type(name, owner.c_str());
}

RASTER_MAP_TYPE gis_raster_map_type(const char *name, const char *mapset)
{
    if (gis_path_exists(gis_file_path("fcell", name, mapset).c_str()))
        return gis_fp_type(name, mapset);
    if (gis_path_exists(gis_file_path("g3dcell", name, mapset).c_str()))
        return DCELL_TYPE;
    return CELL_TYPE;
}

RASTER_MAP_TYPE G_check_fp_type(char *name, char *mapset)
/* determines whether the flotsing points cell file has double or float type */
/* returns DCELL_TYPE for double, FCELL_TYPE for float, -1 for error */
/* f_format file:
   type: float/double
   byte_order: xdr/bytes?
*/
{
    return gis_fp_type(name, mapset);
}

static RASTER_MAP_TYPE gis_fp_type(const char *name, const char *mapset)
{
    const std::string element = gis_raster_misc(name);
    std::string path = gis_file_path(element.c_str(), "f_format", mapset);
    if (!gis_path_exists(path.c_str()))
    {
        G_warning(_("unable to find [%s]"), path.c_str());
        return -1;
    }

    int status;
    struct Key_Value *keys = G_read_key_value_file(path.data(), &status);
    if (status != 0)
    {
        G_warning(_("Unable to open %s"), path.c_str());
        return -1;
    }

    RASTER_MAP_TYPE map_type = -1;
    if (char *type = G_find_key_value("type", keys))
    {
        G_strip(type);
        if (std::strcmp(type, "double") == 0)
            map_type = DCELL_TYPE;
        else if (std::strcmp(type, "float") == 0)
            map_type = FCELL_TYPE;
        else
            G_warning(_("invalid type: field %s in file %s "), type, path.c_str());
    }

    if (map_type >= 0)
    {
        if (char *byte_order = G_find_key_value("byte_order", keys))
        {
            G_strip(byte_order);
            if (std::strcmp(byte_order, "xdr") != 0)
                G_warning("the map %s is not xdr: byte_order: %s", name, byte_order);
            /* here read and translate  byte order if not using xdr */
        }
    }

    G_free_key_value(keys);
    return map_type;
}

bool gis_raster_mapset_matches(const char *name, const char *mapset)
{
    const char *separator = gis_mapset_separator(name);
    return !separator || !mapset || !*mapset ||
           std::strcmp(separator + 1, mapset) == 0;
}

std::string gis_raster_name(const char *name, const char *mapset)
{
    if (!name || !gis_raster_mapset_matches(name, mapset))
        return {};

    const char *separator = gis_mapset_separator(name);
    std::string filename = separator ? std::string(name, separator) : name;
    if (G_legal_filename(filename.data()) == -1)
        return {};
    return filename;
}
