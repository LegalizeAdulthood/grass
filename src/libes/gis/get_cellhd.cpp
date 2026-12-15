/**********************************************************************
 *
 *  G_get_cellhd (name, mapset, cellhd)
 *      char *name                   name of map
 *      char *mapset                 mapset that map belongs to
 *      struct Cell_head *cellhd    structure to hold cell header info
 *
 *  Reads the cell file header information associated with map layer "map"
 *  in mapset "mapset" into the structure "cellhd".
 *
 *  returns:     0  if successful
 *              -1  on fail
 *
 *  note:   a warning message for errors encountered.
 *
 *       Cell header files may contain either grid cell header
 *       information or reclass information.   If it is a reclass
 *       file, it will specify the map and mapset names of the actual
 *       grid cell file being reclassed.  G_get_cellhd(), upon
 *       reading reclass information will go read the cell header
 *       information for the referenced file.  Only one reference is
 *       allowed.
 **********************************************************************/

#include "gis.h"
#include "glocale.h"
#include <gis/raster_metadata.h>


/*!
 * \brief read the raster header
 *
 * The raster header for the raster file
 * <b>name</b> in the specified <b>mapset</b> is read into the
 * <b>cellhd</b> structure.
 * If there is an error reading the raster header file, a diagnostic message is
 * printed and -1 is returned. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param mapset
 *  \param cellhd
 *  \return int
 */

int G_get_cellhd(char *name, char *mapset, struct Cell_head *cellhd)
{
    char real_name[50], real_mapset[50];
    const char *requested = mapset ? mapset : "";
    const bool is_reclass = G_is_reclass(name, mapset, real_name, real_mapset) > 0;

    // A reclass header can refer to one underlying raster header.
    FILE *file = is_reclass ? gis_open_cell_header(real_name, real_mapset) :
                              gis_open_cell_header(name, mapset);
    if (!file)
    {
        if (is_reclass)
        {
            const std::string owner = gis_find_raster_mapset(real_name, real_mapset);
            G_warning(_("Can't read header file for [%s in %s]\n"
                        "It is a reclass of [%s in %s] %s"),
                      name, requested, real_name, real_mapset,
                      owner.empty() ? _("which is missing") :
                                      _("whose header file can't be opened"));
        }
        else
            G_warning(_("Can't open header file for [%s in %s]"), name, requested);
        return -1;
    }

    char *error = G_read_Cell_head(file, cellhd, 1);
    const int closed = fclose(file);
    if (!error && closed == 0)
        return 0;

    if (is_reclass)
        G_warning(_("Can't read header file for [%s in %s]\n"
                    "It is a reclass of [%s in %s] whose header file is invalid\n%s"),
                  name, requested, real_name, real_mapset, error ? error : "");
    else
        G_warning(_("Can't read header file for [%s in %s]\nInvalid format\n%s"),
                  name, requested, error ? error : "");
    G_free(error);
    return -1;
}
