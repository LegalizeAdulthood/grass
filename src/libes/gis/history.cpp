/**********************************************************************
 *
 *  G_read_history (name, mapset, phist)
 *      char *name                   name of map
 *      char *mapset                 mapset that map belongs to
 *      struct History *phist        structure to hold history info
 *
 *  Reads the history information associated with map layer "map"
 *  in mapset "mapset" into the structure "phist".
 *
 *   returns:    0  if successful
 *              -1  on fail
 *
 *  note:   a warning message is printed if the file is incorrect
 *
 **********************************************************************
 *
 *  G_write_history (name, phist)
 *      char *name                   name of map
 *      struct History *phist        structure holding history info
 *
 *  Writes the history information associated with map layer "map"
 *  into current from the structure "phist".
 *
 *   returns:    0  if successful
 *              -1  on fail
 ***********************************************************************
 *
 *  G_short_history (name, type, hist)
 *     char *name             name of cell file
 *     char *type             type of cell file
 *     struct History *hist   History structure to be filled in
 *
 *  Puts local information like time and date, user's name, map name,
 *  and current mapset name into the hist structure
 *
 *  NOTE: use G_write_history() to write the structure.
 **********************************************************************/

#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"


/*!
 * \brief read raster history file
 *
 * This routine reads the history file for
 * the raster file <b>name</b> in <b>mapset</b> into the <b>history</b>
 * structure.
 * A diagnostic message is printed and -1 is returned if there is an error
 * reading the history file. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param mapset
 *  \param history
 *  \return int
 */

int G_read_history (
    char *name,
    char *mapset,
    struct History *hist)
{
    *hist = {};
    FILE *fd = gis_open_mapset_file("hist", name, mapset);
    if (fd)
    {
        char *header[] = {
            hist->mapid, hist->title, hist->mapset, hist->creator,
            hist->maptype, hist->datsrc_1, hist->datsrc_2, hist->keywrd
        };
        bool complete = true;
        for (char *field : header)
        {
            if (!G_getl(field, RECORD_LEN, fd))
            {
                complete = false;
                break;
            }
            G_ascii_check(field);
        }

        if (complete)
        {
            while (hist->edlinecnt < MAXEDLINES &&
                   G_getl(hist->edhist[hist->edlinecnt], RECORD_LEN, fd))
            {
                G_ascii_check(hist->edhist[hist->edlinecnt]);
                ++hist->edlinecnt;
            }
        }

        const bool read_ok = !ferror(fd);
        const int close_status = fclose(fd);
        if (complete && read_ok && close_status == 0)
            return 0;
    }

    G_warning(_("can't get history information for [%s] in mapset [%s]"),
              name, mapset);
    return -1;
}


/*!
 * \brief write raster history file
 *
 * This routine writes the history file for the raster file
 * <b>name</b> in the current mapset from the <b>history</b> structure.
 * A diagnostic message is printed and -1 is returned if there is an error
 * writing the history file. Otherwise, 0 is returned.
 * <b>Note.</b> The <b>history</b> structure should first be initialized
 * using <i>G_short_history.</i>
 *
 *  \param name
 *  \param history
 *  \return int
 */

int G_write_history (
    char *name,
    struct History *hist)
{
    if (hist->edlinecnt >= 0 && hist->edlinecnt <= MAXEDLINES)
    {
        if (FILE *fd = gis_create_mapset_file("hist", name))
        {
            const char *fields[] = {
                hist->mapid, hist->title, hist->mapset, hist->creator,
                hist->maptype, hist->datsrc_1, hist->datsrc_2, hist->keywrd
            };
            for (const char *field : fields)
                fprintf(fd, "%s\n", field);

            for (int line = 0; line < hist->edlinecnt; ++line)
                fprintf(fd, "%s\n", hist->edhist[line]);

            const bool write_ok = !ferror(fd);
            const int close_status = fclose(fd);
            if (write_ok && close_status == 0)
                return 0;
        }
    }

    G_warning(_("can't write history information for [%s]"), name);
    return -1;
}



/*!
 * \brief initialize history structure
 *
 * This routine initializes the
 * <b>history</b> structure, recording the date, user, module name and the
 * raster file <b>name</b> structure. The <b>type</b> is an anachronism from
 * earlier versions of GRASS and should be specified as "raster".
 * <b>Note.</b> This routine only initializes the data structure. It does not
 * write the history file.
 *
 *  \param name
 *  \param type
 *  \param history
 *  \return int
 */

int G_short_history (
    char *name,
    char *type,
    struct History *hist)
{
    *hist = {};
    snprintf(hist->mapid, sizeof hist->mapid, "%s", G_date());
    snprintf(hist->title, sizeof hist->title, "%s", name);
    snprintf(hist->mapset, sizeof hist->mapset, "%s", G_mapset());
    snprintf(hist->creator, sizeof hist->creator, "%s", G_whoami());
    snprintf(hist->maptype, sizeof hist->maptype, "%s", type);
    snprintf(hist->keywrd, sizeof hist->keywrd, "generated by %s", G_program_name());

    return 1;
}
