#include <cstdlib>
#include <cmath>
#include <limits>
#include "gis.h"
#include "globals.h"
#include "local_proto.h"


/***************************************************************************/

int
transform (int datafds[MX], int outfds[MX], int rows, int cols, double eigmat[MX][MX], int bands, CELL mins[MX], CELL maxs[MX])
{
  int i,j,k,l;
  double sum[MX];
  CELL *rowbufs[MX];

  /* allocate row buffers for each band */
  for (i=1; i<=bands; i++)
    if((rowbufs[i] = G_allocate_cell_buf()) == NULL)
      G_fatal_error("unable to allocate cell buffers.");

  for(i=0 ; i<rows ; i++) {
    /* get one row of data */
    for (j=1; j<=bands; j++)
      if (G_get_c_raster_row(datafds[j], rowbufs[j], i) < 0)
        G_fatal_error("Error reading cell map during transform.");

    /* transform each cell in the row */
    for (l=0; l<cols; l++) {
      bool null_cell = false;
      for (k = 1; k <= bands; k++)
        null_cell = null_cell || G_is_c_null_value(&rowbufs[k][l]);
      if (null_cell) {
        for (j = 1; j <= bands; j++)
          G_set_c_null_value(&rowbufs[j][l], 1);
        continue;
      }
      for(j=1 ; j<=bands ; j++) {
        sum[j]=0.0;
        for(k=1 ; k<=bands ; k++)       {
          sum[j] += eigmat[j][k] * (double) rowbufs[k][l];
        }
      }
      for(j=1 ; j<=bands ; j++) {
        const double value = std::trunc(sum[j] + 0.5);
        if (!std::isfinite(value) || value <= std::numeric_limits<CELL>::lowest() ||
            value > std::numeric_limits<CELL>::max())
          G_fatal_error("Transformed cell is outside the supported integer range");
        rowbufs[j][l] = static_cast<CELL>(value);
        if (rowbufs[j][l] > maxs[j]) maxs[j] = rowbufs[j][l];
        if (rowbufs[j][l] < mins[j]) mins[j] = rowbufs[j][l];
      }
    }

    /* output the row of data */
    for (j=1; j<=bands; j++)
      if (G_put_raster_row(outfds[j], rowbufs[j], CELL_TYPE) < 0)
        G_fatal_error("Error writing cell map during transform.");
  }
  for (i=1; i<=bands; i++) G_free(rowbufs[i]);

  fprintf(stderr, "Transform completed.\n");

  return 0;
}

/***************************************************************************/
