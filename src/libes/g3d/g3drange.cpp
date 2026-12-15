#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <gis/gis_fd.h>
#include "gis.h"
#include <g3d/G3d_intern.h>
#include "grass_xdr.h"

/*---------------------------------------------------------------------------*/

void
G3d_range_updateFromTile (
    G3D_Map *map,
    char *tile,
    int rows,
    int cols,
    int depths,
    int xRedundant,
    int yRedundant,
    int zRedundant,
    int nofNum,
    int type)
{
  int y, z, cellType;
  struct FPRange *range;

  range = &(map->range);
  cellType = G3d_g3dType2cellType (type);

  if (nofNum == map->tileSize) {
    G_row_update_fp_range (tile, map->tileSize, range, cellType);
    return;
  }

  if (xRedundant) {
    for (z = 0; z < depths; z++) {
      for (y = 0; y < rows; y++) {
	G_row_update_fp_range (tile, cols, range, cellType);
	tile += map->tileX * G3d_length (type);
      }
      if (yRedundant) tile += map->tileX * yRedundant * G3d_length (type);
    }
    return;
  }

  if (yRedundant) {
    for (z = 0; z < depths; z++) {
      G_row_update_fp_range (tile, map->tileX * rows, range, cellType);
      tile += map->tileXY * G3d_length (type);
    }
    return;
  }

  G_row_update_fp_range (tile, map->tileXY * depths, range, cellType);
}

/*---------------------------------------------------------------------------*/

int
G3d_readRange(char *name, char *mapset, struct FPRange *drange) /* adapted from G_read_fp_range */
{
  struct Range range;
  int fd;
  char buf[200], buf2[200], xname[512], xmapset[512];
  DCELL dcell1, dcell2;
  unsigned char xdr_buf[2 * G3D_XDR_DOUBLE_LENGTH];

  G_init_fp_range(drange);

  fd = -1;

  if (G_name_is_fully_qualified (name, xname, xmapset)) {
    sprintf (buf, "%s/%s", G3D_DIRECTORY, xname);
    sprintf (buf2, "%s@%s", G3D_RANGE_ELEMENT, xmapset); /* == range@mapset */
  } else {
    sprintf (buf, "%s/%s", G3D_DIRECTORY, name);
    sprintf (buf2, "%s", G3D_RANGE_ELEMENT);
  }

  if (G_find_file2 (buf, buf2, mapset)) {
    fd = G_open_old (buf, buf2, mapset);
    if (fd < 0 ) goto error;

    /* if the f_range file exists, but empty */
    if (gis_fd_read(fd, xdr_buf, sizeof(xdr_buf)) != sizeof(xdr_buf)) {
      gis_fd_close(fd);
      return 2;
    }

    dcell1 = grass_xdr::decode_double(xdr_buf);
    dcell2 = grass_xdr::decode_double(xdr_buf + G3D_XDR_DOUBLE_LENGTH);

    G_update_fp_range (dcell1, drange);
    G_update_fp_range (dcell2, drange);
    gis_fd_close(fd) ;
    return 1;
  }

error:
  if (fd >= 0) gis_fd_close(fd);
  sprintf (buf, "can't read range file for [%s in %s]", name, mapset);
  G_warning("%s", buf);
  return -1;
}

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 *  Loads the range into the range structure of <em>map</em>.
 *
 *  \param map
 *  \return 1 ... if successful
 *          0 ... otherwise.
 */

int
G3d_range_load (G3D_Map *map)
{
  if (map->operation == G3D_WRITE_DATA) return 1;
  if (G3d_readRange (map->fileName, map->mapset, &(map->range)) == -1) {
    return 0;
  }

  return 1;
}

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 * Returns in <em>min</em> and <em>max</em> the minimum and maximum values of
 * the range.
 *
 *  \param map
 *  \param min
 *  \param max
 *  \return void
 */

void
G3d_range_min_max (G3D_Map *map, double *min, double *max)
{
  G_get_fp_range_min_max (&(map->range), min, max);
}

/*-------------------------------------------------------------------------*/

static int
writeRange(char *name, struct FPRange *range) /* adapted from G_write_fp_range */
{
  int fd;
  char buf[200], buf2[200], xname[512], xmapset[512];
  unsigned char xdr_buf[2 * G3D_XDR_DOUBLE_LENGTH];

  if (G_name_is_fully_qualified (name, xname, xmapset)) {
    sprintf (buf, "%s/%s", G3D_DIRECTORY, xname);
    sprintf (buf2, "%s@%s", G3D_RANGE_ELEMENT, xmapset); /* == range@mapset */
  } else {
    sprintf (buf, "%s/%s", G3D_DIRECTORY, name);
    sprintf (buf2, "%s", G3D_RANGE_ELEMENT);
  }

  fd = G_open_new (buf, buf2);
  if (fd < 0) goto error;

  if (range->first_time) {
    /* if range hasn't been updated, write empty file meaning NULLs */
    gis_fd_close (fd);
    return 0;
  }

  grass_xdr::encode_double(xdr_buf, range->min);
  grass_xdr::encode_double(xdr_buf + G3D_XDR_DOUBLE_LENGTH, range->max);
  if (gis_fd_write(fd, xdr_buf, sizeof(xdr_buf)) != sizeof(xdr_buf)) {
    gis_fd_close(fd);
    goto error;
  }
  gis_fd_close (fd);
  return 0;

error:
  G_remove(buf, buf2); /* remove the old file with this name */
  sprintf (buf, "can't write range file for [%s in %s]", name, G_mapset());
  G_warning("%s", buf);
  return -1;
}

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 * Writes the range which is stored in the range structure of <em>map</em>. 
 * (This function is invoked automatically when a new file is closed).
 *
 *  \param map
 *  \return 1 ... if successful
 *          0 ... otherwise.
 */

int
G3d_range_write (G3D_Map *map)
{
  char path[4096], element[100];

  G3d_filename (path, G3D_RANGE_ELEMENT, map->fileName, map->mapset);
  remove ( path );

  if (writeRange (map->fileName, &(map->range)) == -1) {
    G3d_error ("G3d_closeCellNew: error in writeRange");
    return 0;
  }

  return 1;
}

/*---------------------------------------------------------------------------*/

int
G3d_range_init (G3D_Map *map)
{
  return G_init_fp_range (&(map->range));
}
