/*
 **********************************************************************
 *
 * G_put_window (window)
 *      write the current mapset window
 **********************************************************************
 *
 * G__put_window (window, dir, name)
 *      write the window 'name' in 'mapset'
 *      returns -1  error
 *               1  ok
 *********************************************************************/

#include "gis.h"
#include "gis_paths.h"

/*!
 * \brief write the database region
 *
 * Writes the database region file (WIND) in the user's current mapset
 * from <b>region.</b> Returns 1 if the region is written ok. Returns -1 if not
 * (no diagnostic message is printed).
 * <b>Warning.</b> Since this routine actually changes the database region, it
 * should only be called by modules which the user knows will change the region.
 * It is probably fair to say that under GRASS 3.0 only the <i>g.region</i>,
 * and <i>d.zoom</i> modules should call this routine.
 *
 *  \param region
 *  \return int
 */

int G_put_window (struct Cell_head *window )
{
    char name[] = "WIND";
    return G__put_window(window, nullptr, name);
}

int G__put_window(struct Cell_head *window, char *dir, char *name)
{
    if (!name)
        return -1;

    char *mapset = G_mapset();
    std::string filename(name);
    if (const char *separator = gis_mapset_separator(name))
    {
        if (std::string(mapset) != separator + 1)
        {
            fprintf(stderr, "G__open(w): xmapset (%s) != G_mapset() (%s)\n",
                    separator + 1, mapset);
            return -1;
        }
        filename.resize(separator - name);
    }
    if (G_legal_filename(filename.data()) == -1)
        return -1;

    if (dir && *dir)
        G__make_mapset_element(dir);

    const std::string path = gis_file_path(dir, filename.c_str(), mapset);
    FILE *fd = fopen(path.c_str(), "w");
    if (!fd)
        return -1;

    const int status = G__write_Cell_head(fd, window, 0);
    const int close_status = fclose(fd);
    return status == 1 && close_status == 0 ? 1 : -1;
}
