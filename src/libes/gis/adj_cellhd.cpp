#include <limits>
#include <cmath>
#include "gis.h"
#include "glocale.h"

/***********************************************************

char *
G_adjust_Cell_head (cellhd, row_flag, col_flag)
    struct Cell_head *cellhd;

 This function fills in missing parts of the input cell header.
 It also makes projection-specific adjustments (such as lat-lon).

 The north, south, east, west parts of the header must be set
 before calling this routine.

 The other parts depend on row_flag and col_flag:

 row_flag TRUE
    the rows in the cell header is already set
    the n-s resolution is to be computed.

 row_flag FALSE
    the n-s resolution in the cell header is already set,
    the rows are to be computed.
    (the resolution may be adjusted to conform to the computed rows)

 col_flag TRUE
    the cols in the cell header is already set
    the e-w resolution is to be computed.

 col_flag FALSE
    the e-w resolution in the cell header is already set,
    the cols are to be computed.
    (the resolution may be adjusted to conform to the computed cols)

 returns an error message, or NULL if ok
 note: don't free this error message.
************************************************************/


/*!
 * \brief adjust cell header
 *
 * This function fills in missing parts of the input
 * cell header (or region).  It also makes projection-specific adjustments. The
 * <b>cellhd</b> structure must have its <i>north, south, east, west</i>,
 * and <i>proj</i> fields set. If <b>row_flag</b> is true, then the north-south
 * resolution is computed from the number of <i>rows</i> in the
 * <b>cellhd</b> structure. Otherwise the number of <i>rows</i> is computed
 * from the north-south resolution in the structure, similarly for
 * <b>col_flag</b> and the number of columns and the east-west resolution. This
 * routine returns NULL if execution occurs without error, otherwise it returns
 * an error message.
 *
 *  \param cellhd
 *  \param row_flag
 *  \param col_flag
 *  \return char * 
 */

char *G_adjust_Cell_head(struct Cell_head *cellhd,int row_flag,int col_flag)
{
    if (!row_flag)
    {
	if (cellhd->ns_res <= 0 || !std::isfinite(cellhd->ns_res))
	    return const_cast<char *>(_("Illegal n-s resolution value"));
    }
    else
    {
	if (cellhd->rows <= 0)
	    return const_cast<char *>(_("Illegal row value"));
    }
    if (!col_flag)
    {
	if (cellhd->ew_res <= 0 || !std::isfinite(cellhd->ew_res))
	    return const_cast<char *>(_("Illegal e-w resolution value"));
    }
    else
    {
	if (cellhd->cols <= 0)
	    return const_cast<char *>(_("Illegal col value"));
    }

    if (!std::isfinite(cellhd->north) || !std::isfinite(cellhd->south) ||
        !std::isfinite(cellhd->east) || !std::isfinite(cellhd->west))
        return const_cast<char *>(_("Invalid coordinates"));

/* for lat/lon, check north,south. force east larger than west */
    if (cellhd->proj == PROJECTION_LL)
    {
	if (cellhd->north > 90.0)
	    return const_cast<char *>(_("Illegal latitude for North"));
	if (cellhd->south < -90.0)
	    return const_cast<char *>(_("Illegal latitude for South"));
        while (cellhd->east <= cellhd->west)
        {
            const double next = cellhd->east + 360.0;
            if (next == cellhd->east)
                return const_cast<char *>(_("Invalid coordinates"));
            cellhd->east = next;
        }
    }

/* check the edge values */
    if (cellhd->north <= cellhd->south)
    {
	if (cellhd->proj == PROJECTION_LL)
	    return const_cast<char *>(_("North must be north of South"));
	else
	    return const_cast<char *>(_("North must be larger than South"));
    }
    if (cellhd->east <= cellhd->west)
	return const_cast<char *>(_("East must be larger than West"));


/* compute rows and columns, if not set */
    const double max_count = static_cast<double>(std::numeric_limits<int>::max()) + 1.0;
    if (!row_flag)
    {
        const double rows = (cellhd->north - cellhd->south + cellhd->ns_res / 2.0)
                            / cellhd->ns_res;
        if (rows >= max_count)
            return const_cast<char *>(_("Invalid coordinates"));
        cellhd->rows = rows < 1 ? 1 : static_cast<int>(rows);
    }
    if (!col_flag)
    {
        const double cols = (cellhd->east - cellhd->west + cellhd->ew_res / 2.0)
                            / cellhd->ew_res;
        if (cols >= max_count)
            return const_cast<char *>(_("Invalid coordinates"));
        cellhd->cols = cols < 1 ? 1 : static_cast<int>(cols);
    }

/* (re)compute the resolutions */
    cellhd->ns_res = (cellhd->north - cellhd->south) / cellhd->rows;
    cellhd->ew_res = (cellhd->east  - cellhd->west)  / cellhd->cols;

    return NULL;
}
