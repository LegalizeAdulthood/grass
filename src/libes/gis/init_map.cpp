/*--------------------------------------------------------------------------*/

/* inititializes the random file with descriptor "fd" with "nofRows" rows
   of zero values columns. each row consists of "nofCols" columns. 
   assumes that the file is rewound and empty.

   returns 1 if successful and 0 for any kind of error. */

#include <gis/implementation.h>
#include <gis/raster_state.h>
#define FCB          gis_raster_state.fileinfo[fd]

/*--------------------------------------------------------------------------*/

int
G_internal_random_d_initialize_0 (int fd, int nofRows, int nofCols)
{
  int row, col;
  double zeroVal, *zeroValP;
  RasterStream * xdrs;
  
  xdrs = &FCB.xdrstream; /* xdr stream is initialized to write into */
  *xdrs = {gis_raster_state.work_buf, static_cast<std::size_t>(FCB.nbytes) * nofCols, 0, true};  /* gis_raster_state.work_buf in 'opencell.c' */

  zeroVal = 0;
  zeroValP = &zeroVal;

  for (col = nofCols; col--;) 
    if (! xdrs->transfer(zeroValP)) {
      G_warning( "G_random_d_initialize_0: xdr_double failed for index %d.\n", 
	       col);
      return -1;
    }

  for (row = 0; row < nofRows; row++) 
    if (G_write_data (fd, row, nofCols) == -1) {
      G_warning( "G_random_d_initialize_0: write failed in row %d.\n", row);
      return -1;
    }
  
  return 1;
}

/*--------------------------------------------------------------------------*/

/* inititializes the random file with descriptor "fd" with "nofRows" rows
   of zero values columns. each row consists of "nofCols" columns. 
   assumes that the file is rewound and empty.

   returns 1 if successful and 0 for any kind of error. */


int
G_internal_random_f_initialize_0 (int fd, int nofRows, int nofCols)
{
  int row, col;
  float zeroVal, *zeroValP;
  RasterStream * xdrs;
  
  
  xdrs = &FCB.xdrstream; /* xdr stream is initialized to write into */
  *xdrs = {gis_raster_state.work_buf, static_cast<std::size_t>(FCB.nbytes) * nofCols, 0, true};  /* gis_raster_state.work_buf in 'opencell.c' */

  zeroVal = 0;
  zeroValP = &zeroVal;

  for (col = nofCols; col--;) 
    if (! xdrs->transfer(zeroValP)) {
      G_warning("G_random_f_initialize_0: xdr_float failed for index %d.\n", 
	       col);
      return 0;
    }

  for (row = 0; row < nofRows; row++) 
    if (G_write_data (fd, row, nofCols) == -1) {
      G_warning( "G_random_f_initialize_0: write failed in row %d.\n", row);
      return 0;
    }
  
  return 1;
}

/*--------------------------------------------------------------------------*/
