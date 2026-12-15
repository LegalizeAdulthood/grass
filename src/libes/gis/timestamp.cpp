/*
 *
 * provides DateTime functions for timestamp management:
 *
 * Authors: Michael Shapiro & Bill Brown, CERL
 *          grid3 functions by Michael Pelizzari, LMCO
 *
 * G_init_timestamp()
 * G_set_timestamp()
 * G_set_timestamp_range()
 * G_format_timestamp()
 * G_scan_timestamp()
 * G_get_timestamps()
 * G_read_raster_timestamp()
 * G_remove_raster_timestamp()
 * G_read_vector_timestamp()
 * G_remove_vector_timestamp()
 * G_read_grid3_timestamp()
 * G_remove_grid3_timestamp()
 * G_write_raster_timestamp()
 * G_write_vector_timestamp()
 * G_write_grid3_timestamp()
 *
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *               License (>=v2). Read the file COPYING that comes with GRASS
 *               for details.
 *
 */

#include <gis/implementation.h>
#include <cerrno>
#include <cstring>
#include <gis/gis_paths.h>
#include "gis.h"
#include "glocale.h"

void G_init_timestamp (struct TimeStamp *ts)
{
    ts->count = 0;
}

void G_set_timestamp (struct TimeStamp *ts, DateTime *dt)
{
    datetime_copy (&ts->dt[0],dt);
    ts->count = 1;
}

void G_set_timestamp_range (
    struct TimeStamp *ts,
    DateTime *dt1,DateTime *dt2)
{
    datetime_copy (&ts->dt[0], dt1);
    datetime_copy (&ts->dt[1], dt2);
    ts->count = 2;
}

int G_read_timestamp_stream (FILE *fd, struct TimeStamp *ts)
{
    char buf[1024];
    char comment[2];

    while (fgets(buf, sizeof(buf), fd))
    {
	if (sscanf (buf, "%1s", comment) != 1 || *comment == '#')
	    continue;
	return (G_scan_timestamp (ts, buf) > 0 ? 0 : -1);
    }
    return -2; /* nothing in the file */
}

int G_write_timestamp_stream ( FILE *fd, struct TimeStamp *ts)
{
    char buf[1024];

    if (G_format_timestamp (ts, buf) < 0)
	return -1;
    return fprintf(fd, "%s\n", buf) < 0 ? -1 : 0;
}


/*!
 * \brief
 *
 * Returns: 1 on success
 * -1 error
 *
 *  \param ts
 *  \param buf
 *  \return int
 */


/*!
 * \brief
 *
 * Returns:
 *  1 on success
 * -1 error
 *
 *  \param ts
 *  \param buf
 *  \return int
 */

int G_format_timestamp (
    struct TimeStamp *ts,
    char *buf)
{
    char temp1[128], temp2[128];
    *buf = 0;
    if (ts->count < 0 || ts->count > 2)
        return -1;
    if (ts->count > 0)
    {
	if (datetime_format (&ts->dt[0],temp1) != 0)
	    return -1;
    }
    if (ts->count > 1)
    {
	if (datetime_format (&ts->dt[1],temp2) != 0)
	    return -1;
    }
    if (ts->count == 1)
	strcpy (buf, temp1);
    else if (ts->count == 2)
	sprintf (buf, "%s / %s", temp1, temp2);

    return 1;
}


/*!
 * \brief
 *
 * Returns: 1 on success
 * -1 error
 *
 *  \param ts
 *  \param buf
 *  \return int
 */


/*!
 * \brief
 *
 * Returns:
 * 1 on success
 * -1 error
 *
 *  \param ts
 *  \param buf
 *  \return int
 */

int G_scan_timestamp (
    struct TimeStamp *ts,
    char *buf)
{
    G_init_timestamp(ts);
    DateTime first, last;
    if (char *slash = std::strchr(buf, '/'))
    {
        std::string start(buf, slash - buf);
        if (datetime_scan(&first, start.data()) != 0 ||
            datetime_scan(&last, slash + 1) != 0)
            return -1;
        G_set_timestamp_range(ts, &first, &last);
    }
    else
    {
        if (datetime_scan(&first, buf) != 0)
            return -1;
        G_set_timestamp(ts, &first);
    }

    return 1;
}


/*!
 * \brief
 *
 * Use to copy the TimeStamp information into Datetimes, so
 * the members of struct TimeStamp shouldn't be accessed directly.
 * count=0 means no datetimes were copied
 * count=1 means 1 datetime was copied into dt1
 * count=2 means 2 datetimes were copied
 *
 *  \param ts
 *  \param dt1
 *  \param dt2
 *  \param count
 *  \return int
 */


/*!
 * \brief copy TimeStamp into Datetimes
 *
 * Use to copy the TimeStamp
 * information into Datetimes, so the members of struct TimeStamp shouldn't be
 * accessed directly.
 * count=0  means no datetimes were copied
 * count=1  means 1 datetime was copied into dt1
 * count=2  means 2 datetimes were copied
 *
 *  \param ts
 *  \param dt1
 *  \param dt2
 *  \param count
 *  \return int
 */

int G_get_timestamps (
    struct TimeStamp *ts,
    DateTime *dt1,DateTime *dt2,
    int *count)
{
    *count = 0;
    if (ts->count > 0)
    {
	datetime_copy (dt1, &ts->dt[0]);
	*count = 1;
    }
    if (ts->count > 1)
    {
	datetime_copy (dt2, &ts->dt[1]);
	*count = 2;
    }

    return 0;
}

/* write timestamp file
 * 1 ok
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 */
static int write_timestamp(
    const char *maptype, const char *mapname, const std::string &element,
    struct TimeStamp *ts)
{
    char buf[1024];
    if (G_format_timestamp(ts, buf) < 0)
    {
        G_warning(_("Invalid timestamp specified for %s map %s in mapset %s"),
                  maptype, mapname, G_mapset());
        return -2;
    }

    FILE *fd = gis_create_mapset_file(element.c_str(), "timestamp");
    if (!fd)
    {
        G_warning(_("Can't create timestamp file for %s map %s in mapset %s"),
                  maptype, mapname, G_mapset());
        return -1;
    }

    const int written = fprintf(fd, "%s\n", buf);
    const int close_status = fclose(fd);
    if (written < 0 || close_status != 0)
    {
        G_warning(_("Can't write timestamp file for %s map %s in mapset %s"),
                  maptype, mapname, G_mapset());
        return -1;
    }
    return 1;
}


/* read timestamp file
 * 0 no timestamp file
 * 1 ok
 * -1 error - can't open timestamp file
 * -2 error - invalid datetime values in timestamp file
 */
static int read_timestamp(
    const char *maptype, const char *mapname, char *mapset,
    std::string element, struct TimeStamp *ts)
{
    char filename[] = "timestamp";
    if (!mapset || !*mapset)
        mapset = G_find_file2(element.data(), filename, nullptr);
    if (!mapset || G_legal_filename(mapset) == -1)
        return 0;

    const std::string path = gis_file_path(element.c_str(), filename, mapset);
    FILE *fd = fopen(path.c_str(), "r");
    if (!fd)
    {
        if (errno == ENOENT || errno == ENOTDIR)
            return 0;
        G_warning(_("Can't open timestamp file for %s map %s in mapset %s"),
                  maptype, mapname, mapset);
        return -1;
    }

    const int status = G_read_timestamp_stream(fd, ts);
    fclose(fd);
    if (status == 0)
        return 1;
    G_warning(_("Invalid timestamp file for %s map %s in mapset %s"),
              maptype, mapname, mapset);
    return -2;
}

static int remove_timestamp(const std::string &element)
{
    const std::string path = gis_file_path(element.c_str(), "timestamp", nullptr);
    if (std::remove(path.c_str()) == 0)
        return 1;
    return errno == ENOENT || errno == ENOTDIR ? 0 : -1;
}


#define RAST_MISC "cell_misc"
#define VECT_MISC "dig_misc"
#define GRID3	  "grid3"


/*!
 * \brief
 *
 * Returns 1 on success.  0 or negative on error.
 *
 *  \param name
 *  \param mapset
 *  \param ts
 *  \return int
 */


/*!
 * \brief Read raster timestamp
 *
 * Returns 1 on success.  0 or negative on error.
 *
 *  \param name
 *  \param mapset
 *  \param ts
 *  \return int
 */

int G_read_raster_timestamp (
    char *name,char *mapset,
    struct TimeStamp *ts)
{
    const std::string element = std::string(RAST_MISC) + "/" + name;
    return read_timestamp("raster", name, mapset, element, ts);
}


/*!
 * \brief
 *
 * Only files in current
 * mapset can be removed Returns: 0 if no file
 * 1 if successful
 * -1 on fail
 *
 *  \param name
 *  \return int
 */


/*!
 * \brief
 *
 * Only timestamp files in current mapset can be removed
 * Returns:
 * 0  if no file
 * 1  if successful
 * -1  on fail
 *
 *  \param name
 *  \return int
 */

int G_remove_raster_timestamp (char *name)
{
    const std::string element = std::string(RAST_MISC) + "/" + name;
    return remove_timestamp(element);
}


/*!
 * \brief
 *
 * Returns 1 on success. 0 or negative on error.
 *
 *  \param name
 *  \param mapset
 *  \param ts
 *  \return int
 */


/*!
 * \brief Read vector timestamp
 *
 * Returns 1 on success.  0 or negative on error.
 *
 *  \param name
 *  \param mapset
 *  \param ts
 *  \return int
 */

int G_read_vector_timestamp (
    char *name,char *mapset,
    struct TimeStamp *ts)
{
    const std::string element = std::string(VECT_MISC) + "/" + name;
    return read_timestamp("vector", name, mapset, element, ts);
}


/*!
 * \brief
 *
 * Only files in current
 * mapset can be removed Returns: 0 if no file
 * 1 if successful
 * -1 on fail
 *
 *  \param name
 *  \return int
 */


/*!
 * \brief
 *
 * Only timestamp files in current mapset can be removed
 * Returns:
 * 0  if no file
 * 1  if successful
 * -1  on fail
 *
 *  \param name
 *  \return int
 */

int G_remove_vector_timestamp (char *name)
{
    const std::string element = std::string(VECT_MISC) + "/" + name;
    return remove_timestamp(element);
}


/*!
 * \brief read grid3 timestamp
 *
 * Returns 1 on success. 0 or
 * negative on error.
 *
 *  \param name
 *  \param mapset
 *  \param ts
 *  \return int
 */

int G_read_grid3_timestamp (
    char *name,char *mapset,
    struct TimeStamp *ts)
{
    const std::string element = std::string(GRID3) + "/" + name;
    return read_timestamp("grid3", name, mapset, element, ts);
}


/*!
 * \brief remove grid3 timestamp
 *
 * Only timestamp files in current mapset can be removed
 * Returns:
 * 0  if no file
 * 1  if successful
 * -1  on fail
 *
 *  \param name
 *  \return int
 */

int G_remove_grid3_timestamp (char *name)
{
    const std::string element = std::string(GRID3) + "/" + name;
    return remove_timestamp(element);
}


/*!
 * \brief
 *
 * Returns: 1 on success
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 *
 *  \param name
 *  \param ts
 *  \return int
 */


/*!
 * \brief
 *
 * Returns:
 * 1 on success.
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 *
 *  \param name
 *  \param ts
 *  \return int
 */

int G_write_raster_timestamp (
    char *name,
    struct TimeStamp *ts)
{
    const std::string element = std::string(RAST_MISC) + "/" + name;
    return write_timestamp("raster", name, element, ts);
}


/*!
 * \brief
 *
 * Returns: 1 on success
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 *
 *  \param name
 *  \param ts
 *  \return int
 */


/*!
 * \brief
 *
 * Returns:
 * 1 on success.
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 *
 *  \param name
 *  \param ts
 *  \return int
 */

int G_write_vector_timestamp (
    char *name,
    struct TimeStamp *ts)
{
    const std::string element = std::string(VECT_MISC) + "/" + name;
    return write_timestamp("vector", name, element, ts);
}


/*!
 * \brief write grid3 timestamp
 *
 * Returns:
 * 1 on success.
 * -1 error - can't create timestamp file
 * -2 error - invalid datetime in ts
 *
 *  \param name
 *  \param ts
 *  \return int
 */

int G_write_grid3_timestamp (
    char *name,
    struct TimeStamp *ts)
{
    const std::string element = std::string(GRID3) + "/" + name;
    return write_timestamp("grid3", name, element, ts);
}
