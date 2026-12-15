/*
 *****************************************************************
 * open routines
 *
 * G_open (element, name, mapset, mode)
 *      char *element         database element name
 *      char *name            map file name
 *      char *mapset          mapset containing map "name"
 *      int mode              0=read, 1=write, 2=read/write
 *
 *      this is the lowest level open routine.
 *      opens the file 'name' in 'element' ("cell", etc)
 *      in mapset 'mapset' according to the i/o 'mode'
 *
 *      mode = 0 (read) will look for 'name' in 'mapset'
 *               and open the file for read only
 *               the file must exist
 *
 *      mode = 1 (write) will create an empty file 'name' in the
 *               current mapset and open the file for write only
 *               'mapset' ignored
 *
 *      mode = 2 (read and write) will open a file in the
 *               current mapset for reading and writing
 *               creating a new file if necessary
 *               'mapset' ignored
 *
 *      returns: open file descriptor (int)
 *               or -1 could not open
 *
 *******************************************************************
 * G_open_new (element, name)
 *      char *element         database element name
 *      char *name            map file name
 *
 *      creates 'name' in the current mapset and opens it
 *      for write only.
 *
 *      returns: open file descriptor (int)
 *               or -1 could not open
 *
 *******************************************************************
 * G_open_old (element, name, mapset)
 *      char *element         database element name
 *      char *name            map file name
 *      char *mapset          mapset containing map "name"
 *
 *      opens 'name' in 'mapset' for read only.
 *
 *      returns: open file descriptor (int)
 *               or -1 could not open
 *
 *******************************************************************
 * G_fopen_new (element, name)
 *      char *element         database element name
 *      char *name            map file name
 *
 *      creates 'name' in the current mapset and opens it
 *      for write only.
 *
 *      returns: open file descriptor (FILE *)
 *               or NULL could not open
 *
 *******************************************************************
 * G_fopen_old (element, name, mapset)
 *      char *element         database element name
 *      char *name            map file name
 *
 *      opens 'name' in 'mapset' for read only.
 *
 *      returns: open file descriptor (FILE *)
 *               or NULL could not open
 *******************************************************************/

#include <gis/implementation.h>
#include <gis/gis_fd.h>
#include "gis.h"
#include <gis/gis_paths.h>

static std::string database_path(char *element, char *name, char *mapset, bool writing)
{
    if (!name || !*name)
        return {};

    std::string filename(name);
    const char *owner = writing ? G_mapset() : mapset;
    if (const char *separator = gis_mapset_separator(name))
    {
        if (owner && *owner && std::string(owner) != separator + 1)
        {
            if (writing)
                fprintf(stderr, "G_open(w): xmapset (%s) != G_mapset() (%s)\n",
                        separator + 1, owner);
            else
                fprintf(stderr, "G_open(r): mapset (%s) doesn't match xmapset (%s)\n",
                        owner, separator + 1);
            return {};
        }
        filename.resize(separator - name);
        owner = separator + 1;
    }
    if (G_legal_filename(filename.data()) == -1)
        return {};

    /* An unspecified read mapset searches the location's mapset path. */
    if (!owner || !*owner)
    {
        owner = G_find_file2(element, filename.data(), nullptr);
        if (!owner)
            return {};
    }
    std::string valid_owner(owner);
    if (G_legal_filename(valid_owner.data()) == -1)
        return {};

    if (writing && element && *element)
    {
        std::string directory(element);
        G_make_mapset_element(directory.data());
    }
    return gis_file_path(element, filename.c_str(), owner);
}

int G_open(char *element, char *name, char *mapset, int mode)
{
    G_check_gisinit();
    if (mode < 0 || mode > 2)
        return -1;

    /* READ uses an existing file. WRITE truncates or creates it.
       UPDATE opens a file for reading and writing, creating if needed. */
    const std::string path = database_path(element, name, mapset, mode != 0);
    if (path.empty())
        return -1;
    const int modes[] = {O_RDONLY, O_WRONLY | O_CREAT | O_TRUNC, O_RDWR | O_CREAT};
    return gis_fd_open(path.c_str(), modes[mode]);
}

static FILE *open_stream(char *element, char *name, char *mapset,
                         const char *mode, bool writing)
{
    G_check_gisinit();
    const std::string path = database_path(element, name, mapset, writing);
    return path.empty() ? nullptr : fopen(path.c_str(), mode);
}

/*!
 * \brief open a new database file
 *
 * The database file <b>name</b> under the <b>element</b> in the
 * current mapset is created and opened for writing (but not reading).
 * The UNIX open( ) routine is used to open the file. If the file does not exist,
 * -1 is returned. Otherwise the file is positioned at the end of the file and
 * the file descriptor from the open( ) is returned.
 *
 *  \param element
 *  \param name
 *  \return int
 */

int G_open_new (char *element,char *name)
{
    return G_open (element, name, G_mapset(), 1);
}


/*!
 * \brief open a database file for reading
 *
 * The database file <b>name</b> under the
 * <b>element</b> in the specified <b>mapset</b> is opened for reading (but
 * not for writing).
 * The UNIX open( ) routine is used to open the file. If the file does not exist,
 * -1 is returned. Otherwise the file descriptor from the open( ) is returned.
 *
 *  \param element
 *  \param name
 *  \param mapset
 *  \return int
 */

int G_open_old (char *element,char *name,char *mapset)
{
    return G_open (element, name, mapset, 0);
}


/*!
 * \brief open a database file for update
 *
 * The database file <b>name</b> under the <b>element</b> in the
 * current mapset is opened for reading and writing.
 * The UNIX open( ) routine is used to open the file. If the file does not exist,
 * -1 is returned. Otherwise the file is positioned at the end of the file and
 * the file descriptor from the open( ) is returned.
 *
 *  \param element
 *  \param name
 *  \return int
 */

int G_open_update (char *element,char *name)
{
    int fd;
    fd = G_open (element, name, G_mapset(), 2);
    if (fd >= 0 && gis_fd_seek(fd, 0, SEEK_END) < 0)
    {
        gis_fd_close(fd);
        return -1;
    }
    return fd;
}


/*!
 * \brief open a new database file
 *
 * The database file <b>name</b> under the <b>element</b> in the
 * current mapset is created and opened for writing (but not reading).
 * The UNIX fopen( ) routine, with "w" write mode, is used to open the file.  If
 * the file does not exist, the NULL pointer is returned. Otherwise the file is
 * positioned at the end of the file and the file descriptor from the fopen( ) is
 * returned.
 *
 *  \param element
 *  \param name
 *  \return FILE *
 */

FILE *G_fopen_new(char *element, char *name)
{
    return open_stream(element, name, nullptr, "w", true);
}

/*!
 * \brief open a database file for reading
 *
 * The database file <b>name</b> under the
 * <b>element</b> in the specified <b>mapset</b> is opened for reading (but
 * not for writing).
 * The UNIX fopen( ) routine, with "r" read mode, is used to open the file.  If
 * the file does not exist, the NULL pointer is returned. Otherwise the file
 * descriptor from the fopen( ) is returned.
 *
 *  \param element
 *  \param name
 *  \param mapset
 *  \return FILE *
 */

FILE *G_fopen_old(char *element, char *name, char *mapset)
{
    return open_stream(element, name, mapset, "r", false);
}

FILE *G_fopen_append(char *element, char *name)
{
    return open_stream(element, name, nullptr, "a", true);
}

FILE *G_fopen_modify(char *element, char *name)
{
    G_check_gisinit();
    const std::string path = database_path(element, name, nullptr, true);
    if (path.empty())
        return nullptr;
    FILE *file = fopen(path.c_str(), "r+");
    if (!file && errno == ENOENT)
    {
        const int fd = gis_fd_open(path.c_str(), O_CREAT | O_EXCL | O_RDWR);
        if (fd >= 0)
            gis_fd_close(fd);
        if (fd >= 0 || errno == EEXIST)
            file = fopen(path.c_str(), "r+");
    }
    return file;
}
