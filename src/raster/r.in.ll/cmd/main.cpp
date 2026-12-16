#include <algorithm>
#include <cstdlib>
#include <limits>
#include <gis/gis_fd.h>
#include "CC.h"
#include "rowio.h"
#include "geo.h"
#include "local_proto.h"

int main (int argc, char *argv[])
{
    ROWIO geo_data{};
    CELL *utm_data, *uptr;

    struct Cell_head utm;
    struct GEO geo;
    int ll_fd;
    int cell_fd;
    char *infile;
    char *outfile;
    std::int64_t n, nr;
    double north, east;
    double lat, lon;
    int row, col;
    int lrow, lcol;

    G_gisinit (argv[0]);

    getargs (argc, argv, &geo, &infile, &outfile);

    G_get_window (&utm);

    if (G_projection() != PROJECTION_UTM)
	G_fatal_error("This program only works within a UTM database");

    if (G_legal_filename (outfile) < 0)
    {
	fprintf (stderr,"%s - illegal raster file name\n", outfile);
	exit(1);
    }

    if ((ll_fd = gis_fd_open(infile, O_RDONLY)) < 0)
    {
	perror (infile);
	exit(1);
    }

/* check input file size */
    if (geo.ncols > std::numeric_limits<int>::max() / geo.bpc)
        G_fatal_error("Input rows exceed the supported size");
    const int row_size = geo.ncols * geo.bpc;
    const std::int64_t expected = static_cast<std::int64_t>(geo.nrows) * row_size;
    const std::int64_t size = gis_fd_seek(ll_fd, 0, SEEK_END);
    if (size < expected)
    {
	fprintf (stderr, "%s - file size too small for input specifications\n",
		infile);
	exit(1);
    }
    if (size > expected)
    {
	fprintf (stderr,"warning: %s - file bigger than input specifications\n",
		infile);
    }

/* set the conversion parameters */
    CC_u2ll_spheroid_parameters (geo.a, geo.e);
    CC_u2ll_zone (utm.zone);

/* find out how many rows of input per row of output */
    CC_u2ll_north (utm.north);
    CC_u2ll (utm.east, &lat, &lon);
    row_col (&geo, lat, lon, &lrow, &lcol);
    nr = lrow;
    CC_u2ll (utm.west, &lat, &lon);
    row_col (&geo, lat, lon, &lrow, &lcol);
    nr -= lrow;
    if (nr < 0) nr = -nr;

    CC_u2ll_north (utm.south);
    CC_u2ll (utm.east, &lat, &lon);
    row_col (&geo, lat, lon, &lrow, &lcol);
    n = lrow;
    CC_u2ll (utm.west, &lat, &lon);
    row_col (&geo, lat, lon, &lrow, &lcol);
    n -= lrow;
    if (n < 0) n = -n;
    if (n > nr) nr = n;
    const int cache_rows = static_cast<int>(std::min<std::int64_t>(geo.nrows, nr + 4));
    /* A few extra rows allow for the slant across the UTM region. */

/* set up the input paging */
    if (rowio_setup(&geo_data, ll_fd, cache_rows, row_size, getrow, nullptr) < 0)
        G_fatal_error("Cannot allocate input row cache");

    cell_fd = G_open_cell_new (outfile);
    if (cell_fd < 0)
    {
	fprintf (stderr, "can't open new raster file %s\n", outfile);
	exit(1);
    }

    utm_data = G_allocate_cell_buf();


    north = utm.north - utm.ns_res/2 ;
    for (row = 0; row < utm.rows; row++)
    {
	CC_u2ll_north (north);

	east = utm.west + utm.ew_res/2 ;
	uptr = utm_data;
	for (col = 0; col < utm.cols; col++)
	{
	    CC_u2ll (east, &lat, &lon);
	    *uptr++ = geo_value (lat, lon, &geo, &geo_data);
	    east += utm.ew_res;
	}
	if (G_put_raster_row(cell_fd, utm_data, CELL_TYPE) < 0) {
	    G_unopen_cell(cell_fd);
	    G_fatal_error("Cannot write raster row %d", row);
	}
	north -= utm.ns_res ;
    }
    G_free(utm_data);
    rowio_release(&geo_data);
    gis_fd_close(ll_fd);
    return G_close_cell(cell_fd) < 0 ? 1 : 0;
}

int
getrow (int fd, char *buf, int row, int len)
{
    if (gis_fd_seek(fd, static_cast<std::int64_t>(row) * len, SEEK_SET) >= 0 &&
        gis_fd_read(fd, buf, len) == len)
	return 1;
    fprintf (stderr, "WARNING: error reading row %d of input file\n", row);
    G_zero (buf, len);
    return 1;
}
