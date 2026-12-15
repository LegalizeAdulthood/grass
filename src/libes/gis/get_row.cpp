/**********************************************************************
 *
 *   get_row_nomask() works for all map types and doesn't consider
 *   null row corresponding to the requested row 
 *
 *   G_get_map_row(fd, buf, row)
 *      int fd                     file descriptor for the opened map
 *      CELL *buf                  buffer for the row to be placed into
 *      int row                    data row desired
 *
 *   G_get_raster_row(fd, buf, row, data_type)
 *      int fd                     file descriptor for the opened map
 *      void *buf                  buffer for the row to be placed into
 *      int row                    data row desired
 *      RASTER_MAP_TYPE data_type  FCELL_TYPE, DCELL_TYPE, or CELL_TYPE.
 *
 *   G_get_c_raster_row(fd, buf, row)
 *      int fd                     file descriptor for the opened map
 *      CELL *buf                  buffer for the row to be placed into
 *      int row                    data row desired
 *
 *   G_get_f_raster_row(fd, buf, row)
 *      int fd                     file descriptor for the opened map
 *      FCELL *buf                 buffer for the row to be placed into
 *      int row                    data row desired
 *
 *   G_get_d_raster_row(fd, buf, row)
 *      int fd                     file descriptor for the opened map
 *      DCELL *buf                 buffer for the row to be placed into
 *      int row                    data row desired
 *
 *   Reads appropriate information into the buffer "buf" associated 
 *   with the requested row "row".  "buf" is associated with the
 *   current window.
 *
 *   Note, that the type of the data in "buf" (say X) is independent of 
 *   the type of the data in the file described by fd (say Y).
 *
 *   Step 1:  Read appropriate raw map data into a intermediate buffer.
 *   Step 2:  Convert the data into a CPU readable format, and subsequently
 *            resample the data. the data is stored in a second intermediate 
 *            buffer (the type of the data in this buffer is Y).
 *   Step 3:  Convert this type Y data into type X data and store it in
 *            buffer "buf". Conversion is performed in functions 
 *            "transfer_to_cell_XY". (For details of the conversion between
 *            two particular types check the functions).
 *   Step 4:  read or simmulate null value row and zero out cells corresponding 
 *            to null value cells. The masked out cells are set to null when the
 *            mask exists. (the MASK is taken care of by null values
 *            (if the null file doesn't exist for this map, then the null row
 *            is simulated by assuming that all zero are nulls *** in case
 *            of G_get_raster_row() and assuming that all data is valid 
 *            in case of G_get_f/d_raster_row(). In case of deprecated function
 *            G_get_map_row() all nulls are converted to zeros (so there are
 *	      no embedded nulls at all). Also all masked out cells become zeros.
 *
 *   returns:    1  if successful
 *               0  row requested not within window
 *              -1  on fail
 *
 *   diagnostics: first read request (for each open cell file)
 *                that fails will generate a warning message.
 *                subsequent failures will be silent.
 **********************************************************************
 *   G_get_null_value_row(fd, buf, row)
 *      int fd                     file descriptor for the opened map
 *      char *buf                  buffer for the row to be placed into
 *      int row                    data row desired
 *
 *   read or simmulate null value row and set the cells corresponding 
 *   to null value to 1. The masked out cells are set to null when the
 *   mask exists. (the MASK is taken care of by null values
 *   (if the null file doesn't exist for this map, then the null row
 *   is simulated by assuming that all zeros in raster map are nulls.
 *   Allso all masked out cells become nulls.
 *
 **********************************************************************/

#include <gis/implementation.h>
#include <limits>
#include <string.h>
#include <sys/types.h>

#include <gis/gis_fd.h>
/* The former system RPC headers needed rpc/types.h on SGI. */

#include "config.h"
#include "glocale.h"

#include <gis/raster_state.h>

/*--------------------------------------------------------------------------*/

#define NULL_FILE   "null"

/*--------------------------------------------------------------------------*/

static int embed_nulls(int, void *, int, RASTER_MAP_TYPE, int, int);

/*--------------------------------------------------------------------------*/

static int compute_window_row(int fd, int row, int *cellRow)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    double f;
    int r;

    /* check for row in window */
    if (row < 0 || row >= grass_window.rows)
    {
	G_warning(_("[%s in %s] - read request for row %d is outside region"),
		  fcb->name, fcb->mapset, row);
    
	return -1;
    }

    /* convert window row to cell file row */
    f = row * fcb->C1 + fcb->C2;
    r = (int) f;
    if (f < r) /* adjust for rounding up of negatives */
	r--;

    if (r < 0 || r >= fcb->cellhd.rows)
	return 0;

    *cellRow = r;

    return 1;
}

/*--------------------------------------------------------------------------*/

static void do_reclass_int(int fd, void *cell, int null_is_zero)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    CELL *c = static_cast<CELL *>(cell);
    CELL *reclass_table = fcb->reclass.table;
    CELL min = fcb->reclass.min;
    CELL max = fcb->reclass.max;
    int i;
  
    for (i = 0; i < grass_window.cols; i++)
    {
	if (G_is_c_null_value(&c[i])) 
	{
	    if (null_is_zero)
		c[i] = 0;
	    continue;
	}

	if (c[i] < min || c[i] > max)
	{
	    if (null_is_zero)
		c[i] = 0;
	    else
		G_set_c_null_value(&c[i], 1);
	    continue;
	}

	c[i] = reclass_table[c[i] - min];

	if (null_is_zero && G_is_c_null_value(&c[i]))
	    c[i] = 0;
    }
}

/*--------------------------------------------------------------------------*/

static int read_data_fp_compressed(int fd, int row, unsigned char *data_buf, int *nbytes)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    std::int64_t t1 = fcb->row_ptr[row];
    std::int64_t t2 = fcb->row_ptr[row + 1];
    if (t1 < 0 || t2 <= t1 || t2 - t1 > std::numeric_limits<int>::max())
        return -1;
    const int readamount = static_cast<int>(t2 - t1);
    const int bufsize = fcb->cellhd.cols * fcb->nbytes;

    if (gis_fd_seek(fd, t1, 0) < 0)
	return -1;

    *nbytes = fcb->nbytes;

    if (G_zlib_read(fd, readamount, data_buf, bufsize) != bufsize)
	return -1;

    return 0;
}

/*--------------------------------------------------------------------------*/

static bool rle_decompress(
    unsigned char *dst, const unsigned char *src, int nbytes, int size, int cols)
{
    if (size % (nbytes + 1) != 0)
        return false;
    int pairs = size / (nbytes + 1);
    int i;

    for (i = 0; i < pairs; i++)
    {
	int repeat = *src++;
	if (repeat > cols)
	    return false;
	cols -= repeat;
	int j;

	for (j = 0; j < repeat; j++)
	{
	    memcpy(dst, src, nbytes);
	    dst += nbytes;
	}

	src += nbytes;
    }
    return cols == 0;
}

static int read_data_compressed(int fd, int row, unsigned char *data_buf, int *nbytes)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    std::int64_t t1 = fcb->row_ptr[row];
    std::int64_t t2 = fcb->row_ptr[row + 1];
    if (t1 < 0 || t2 <= t1 || t2 - t1 > gis_raster_state.compressed_buf_size)
        return -1;
    int readamount = static_cast<int>(t2 - t1);
    unsigned char *cmp = gis_raster_state.compressed_buf;
    int n;

    if (gis_fd_seek(fd, t1, 0) < 0)
	return -1;

    if (gis_fd_read(fd, cmp, readamount) != readamount)
	return -1;
  
    /* Now decompress the row */
    if (fcb->cellhd.compressed > 0)
    {
	/* one byte is nbyte count */
	n = *nbytes = *cmp++;
	readamount--;
    }
    else
	/* pre 3.0 compression */
	n = *nbytes = fcb->nbytes;
  
    if (n < 1 || n > fcb->nbytes)
        return -1;
    const int row_size = n * fcb->cellhd.cols;
    if (fcb->cellhd.compressed < 0 || readamount < row_size)
    {
        if (fcb->cellhd.compressed == 2)
            return G_zlib_expand(cmp, readamount, data_buf, row_size) == row_size ? 0 : -1;
        return rle_decompress(data_buf, cmp, n, readamount, fcb->cellhd.cols) ? 0 : -1;
    }
    if (readamount != row_size)
        return -1;
    memcpy(data_buf, cmp, readamount);

    return 0;
}

/*--------------------------------------------------------------------------*/

static int read_data_uncompressed(int fd, int row, unsigned char *data_buf, int *nbytes)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int bufsize = fcb->cellhd.cols * fcb->nbytes;

    *nbytes = fcb->nbytes;

    if (gis_fd_seek(fd, (std::int64_t) row * bufsize, 0) == -1)
	return -1;
  
    if (gis_fd_read(fd, data_buf, bufsize) != bufsize)
	return -1;

    return 0;
}

/*--------------------------------------------------------------------------*/

/* Actually read a row of data in */

static int read_data(int fd, int row, unsigned char *data_buf, int *nbytes)
{
  struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];

  if (!fcb->cellhd.compressed)
    return read_data_uncompressed(fd, row, data_buf, nbytes);

  /* map is in compressed form */

  if (fcb->map_type == CELL_TYPE)
    return read_data_compressed(fd, row, data_buf, nbytes);
  else
    return read_data_fp_compressed(fd, row, data_buf, nbytes);
}

/*--------------------------------------------------------------------------*/

/* copy cell file data to user buffer translated by window column mapping */

static void cell_values_int(
    int fd, unsigned char *data, COLUMN_MAPPING *cmap, int nbytes,
    void *cell, int n)
{
    CELL *c = static_cast<CELL *>(cell);
    COLUMN_MAPPING cmapold = 0;
    int big = nbytes >= sizeof(CELL);
    int i;

    for (i = 0; i < n; i++)
    {
	unsigned char *d;
	int neg;
	CELL v;
	int j;

	if (!cmap[i])
	{
	    c[i] = 0;
	    continue;
	}

	if (cmap[i] == cmapold)
	{
	    c[i] = c[i-1];
	    continue;
	}

	d = data + (cmap[i] - 1) * nbytes;

	if (big && (*d & 0x80))
	{
	    neg = 1;
	    v = *d++ & 0x7f;
	}
	else
	{
	    neg = 0;
	    v = *d++;
	}

	for (j = 1; j < nbytes; j++)
	    v = (v << 8) + *d++;
 
	c[i] = neg ? -v : v;

	cmapold = cmap[i];
    }
}

/*--------------------------------------------------------------------------*/

static void cell_values_float(
    int fd, unsigned char *data, COLUMN_MAPPING *cmap, int nbytes,
    void *cell, int n)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    FCELL *c = static_cast<FCELL *>(cell);
    COLUMN_MAPPING cmapold = 0;
    RasterStream * xdrs = &fcb->xdrstream;
    int i;

    /* xdr stream is initialized to read from */
    /* fcb->data in 'opencell.c' */
    xdrs->position = 0;

    for (i = 0; i < n; i++)
    {
	if (!cmap[i])
	{
	    c[i] = 0;
	    continue;
	}

	if (cmap[i] == cmapold)
	{
	    c[i] = c[i-1];
	    continue;
	}

	if (cmap[i] < cmapold)
	{
	    xdrs->position = 0;
	    cmapold = 0;
	}

	while (cmapold++ != cmap[i]) /* skip */
	    if (!xdrs->transfer(&c[i]))
	    {
		G_fatal_error("cell_values_float: xdr_float failed for index %d.", i);
		return;
	    } 

	cmapold--;
    }
}

/*--------------------------------------------------------------------------*/

static void cell_values_double(
    int fd, unsigned char *data, COLUMN_MAPPING *cmap, int nbytes,
    void *cell, int n)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    DCELL *c = static_cast<DCELL *>(cell);
    COLUMN_MAPPING cmapold = 0;
    RasterStream * xdrs = &fcb->xdrstream;
    int i;

    /* xdr stream is initialized to read from */
    /* fcb->data in 'opencell.c' */
    xdrs->position = 0;

    for (i = 0; i < n; i++)
    {
	if (!cmap[i])
	{
	    c[i] = 0;
	    continue;
	}

	if (cmap[i] == cmapold)
	{
	    c[i] = c[i-1];
	    continue;
	}

	if (cmap[i] < cmapold)
	{
	    xdrs->position = 0;
	    cmapold = 0;
	}

	while (cmapold++ != cmap[i]) /* skip */
	    if (!xdrs->transfer(&c[i]))
	    {
		G_fatal_error(_("cell_values_double: xdr_double failed for index %d."), i);
		return;
	    } 
	
	cmapold--;
    }
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

/* transfer_to_cell_XY takes bytes from fcb->data, converts these bytes with
   the appropriate procedure (e.g. XDR or byte reordering) into type X 
   values which are put into array gis_raster_state.work_buf.
   finally the values in gis_raster_state.work_buf are converted into
   type Y and put into 'cell'.
   if type X == type Y the intermediate step of storing the values in 
   gis_raster_state.work_buf might be ommited. check the appropriate function for XY to
   determine the procedure of conversion. 
*/

/*--------------------------------------------------------------------------*/

static void transfer_to_cell_XX(int fd, void *cell)
{
    static void (*cell_values_type[3])(int fd, unsigned char *data, COLUMN_MAPPING *cmap, int nbytes, void *cell, int n) = {
	cell_values_int,
	cell_values_float,
	cell_values_double
    };
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];

    (cell_values_type[fcb->map_type])(
	fd, fcb->data, fcb->col_map, fcb->cur_nbytes, cell, grass_window.cols);
}

/*--------------------------------------------------------------------------*/

static void transfer_to_cell_fi(int fd, void *cell)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((CELL *) cell)[i] = (fcb->col_map[i] == 0)
	    ? 0
	    : G_quant_get_cell_value(&fcb->quant, ((FCELL *) gis_raster_state.work_buf)[i]);
}

static void transfer_to_cell_di(int fd, void *cell)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((CELL *) cell)[i] = (fcb->col_map[i] == 0)
	    ? 0
	    : G_quant_get_cell_value(&fcb->quant, ((DCELL *) gis_raster_state.work_buf)[i]);
}

/*--------------------------------------------------------------------------*/

static void transfer_to_cell_if(int fd, void *cell)
{
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((FCELL *) cell)[i] = ((CELL *) gis_raster_state.work_buf)[i];
}

static void transfer_to_cell_df(int fd, void *cell)
{
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((FCELL *) cell)[i] = ((DCELL *) gis_raster_state.work_buf)[i];
}

/*--------------------------------------------------------------------------*/

static void transfer_to_cell_id(int fd, void *cell)
{
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((DCELL *) cell)[i] = ((CELL *) gis_raster_state.work_buf)[i];
}

static void transfer_to_cell_fd(int fd, void *cell)
{
    int i;

    transfer_to_cell_XX(fd, gis_raster_state.work_buf);

    for (i = 0; i < grass_window.cols; i++)
	((DCELL *) cell)[i] = ((FCELL *) gis_raster_state.work_buf)[i];
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

static int get_map_row_nomask(int fd, void *rast, int row, RASTER_MAP_TYPE data_type)
{
    static void (*transfer_to_cell_FtypeOtype[3][3])(int fd, void *cell) =
	{{transfer_to_cell_XX, transfer_to_cell_if, transfer_to_cell_id},
	 {transfer_to_cell_fi, transfer_to_cell_XX, transfer_to_cell_fd},
	 {transfer_to_cell_di, transfer_to_cell_df, transfer_to_cell_XX}};
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int r;
    int rowStatus;

    rowStatus = compute_window_row(fd, row, &r);

    if (rowStatus <= 0)
    {
	fcb->cur_row = -1;
	G_zero_raster_buf(rast, data_type);
	return rowStatus;
    }

    /* read cell file row if not in memory */
    if (r != fcb->cur_row)
    {
	fcb->cur_row = r;

	if (read_data(fd, fcb->cur_row, fcb->data, &fcb->cur_nbytes) < 0)
	{
	    fcb->cur_row = -1;
	    G_zero_raster_buf(rast, data_type);

	    if (!fcb->io_error)
	    {
		G_warning(_("error reading %smap [%s] in mapset [%s], row %d"),
			  fcb->cellhd.compressed ? "compressed " : "",
			  fcb->name, fcb->mapset, r);
		fcb->io_error = 1;
	    }
	    return -1;
	}
    }

    (transfer_to_cell_FtypeOtype[fcb->map_type][data_type])(fd, rast);

    return 1;
}

/*--------------------------------------------------------------------------*/

static int get_map_row_no_reclass(
    int fd, void *rast, int row, RASTER_MAP_TYPE data_type,
    int null_is_zero, int with_mask)
{
    int stat;

    stat = get_map_row_nomask(fd, rast, row, data_type);
    if (stat < 0)
	return stat;

    stat = embed_nulls(fd, rast, row, data_type, null_is_zero, with_mask);
    if (stat < 0)
	return stat;

    return 1;
}

/*--------------------------------------------------------------------------*/

static int get_map_row(
    int fd, void *rast, int row, RASTER_MAP_TYPE data_type,
    int null_is_zero, int with_mask)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int size = G_raster_size(data_type);
    void *buf;
    int type;
    int stat;
    int i;

    if (fcb->reclass_flag && data_type != CELL_TYPE)
    {
	buf = gis_raster_state.temp_buf;
	type = CELL_TYPE;
    }
    else
    {
	buf = rast;
	type = data_type;
    }

    stat = get_map_row_no_reclass(fd, buf, row, type, null_is_zero, with_mask);
    if (stat < 0)
	return stat;

    if (!fcb->reclass_flag) 
	return 1;

    /* if the map is reclass table, get and
       reclass CELL row and copy results to needed type  */

    do_reclass_int(fd, buf, null_is_zero);

    if (data_type == CELL_TYPE)
	return 1;

    for (i = 0; i < grass_window.cols; i++)
    {
	G_set_raster_value_c(rast, gis_raster_state.temp_buf[i], data_type);
	rast = G_incr_void_ptr(rast, size);
    }

    return 1;
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

/*!
 * \brief read a raster file (without masking)
 *
 * This routine reads the specified <b>row</b>
 * from the raster file open on file descriptor <b>fd</b> into the
 * <b>cell</b> buffer like G_get_map_row() does. The difference is that
 * masking is suppressed. If the user has a mask set, G_get_map_row( ) will
 * apply the mask but G_get_map_row_nomask() will ignore it.
 * This routine prints a diagnostic message and returns -1 if there is an error 
 * reading the raster file. Otherwise a nonnegative value is returned.
 * <b>Note.</b> Ignoring the mask is not generally acceptable. Users expect 
 * the mask to be applied. However, in some cases ignoring the mask is 
 * justified. For example, the GRASS modules <i>r.describe</i>, which reads 
 * the raster file directly to report all data values in a raster file, and 
 * <i>r.slope.aspect</i>, which produces slope and aspect from elevation, 
 * ignore both the mask and the region. However, the number of GRASS modules 
 * which do this should be minimal. See Mask for more information 
 * about the mask.
 *
 *  \param fd
 *  \param cell
 *  \param row
 *  \return int
 */

int G_get_map_row_nomask(int fd, CELL *buf, int row)
{
    return get_map_row(fd, buf, row, CELL_TYPE, 1, 0);
}

/*!
 * \brief 
 *
 *  Same as <tt>G_get_f_raster_row()</tt>
 *  except no masking occurs.
 *
 *  \param fd
 *  \param fcell
 *  \param row
 *  \param map_type
 *  \return int
 */

int G_get_raster_row_nomask(int fd, void *buf, int row, RASTER_MAP_TYPE data_type)
{
    return get_map_row(fd, buf, row, data_type, 0, 0);
}

/*!
 * \brief 
 *
 * Same as <tt>G_get_c_raster_row()</tt> except no masking occurs.
 *
 *  \param fd
 *  \param buf
 *  \param row
 *  \return int
 */

int G_get_c_raster_row_nomask(int fd, CELL *buf, int row)
{
    return G_get_raster_row_nomask(fd, buf, row, CELL_TYPE);
}

/*!
 * \brief 
 *
 * Same as <tt>G_get_f_raster_row()</tt> except no masking occurs.
 *
 *  \param fd
 *  \param fcell
 *  \param row
 *  \return int
 */

int G_get_f_raster_row_nomask(int fd, FCELL *buf, int row)
{
    return G_get_raster_row_nomask(fd, buf, row, FCELL_TYPE);
}

/*!
 * \brief 
 *
 * Same as <tt>G_get_d_raster_row()</tt> except no masking occurs.
 *
 *  \param fd
 *  \param dcell
 *  \param row
 *  \return int
 */

int G_get_d_raster_row_nomask(int fd, DCELL *buf, int row)
{
    return G_get_raster_row_nomask(fd, buf, row, DCELL_TYPE);
}

/*--------------------------------------------------------------------------*/

/*!
 * \brief 
 *
 * If the map is floating-point, quantize the
 * floating-point values to integer using the quantization rules established for
 * the map when the map was opened for reading (this quantization is read from
 * cell_misc/name/f_quant file, but can be reset after opening raster map by
 * G_set_quant_rules()).
 * NULL values are converted to zeros.
 * <b>This routine is deprecated!!</b>
 *
 *  \return int
 */

int G_get_map_row(int fd, CELL *buf, int row)
{
    return get_map_row(fd, buf, row, CELL_TYPE, 1, 1);
}

/*!
 * \brief 
 *
 * If <em>data_type</em> is CELL_TYPE, calls
 * G_get_c_raster_row(fd, (CELL *) rast, row);
 * If <em>data_type</em> is FCELL_TYPE, calls G_get_f_raster_row(fd, (FCELL *) rast, row);
 * If <em>data_type</em> is DCELL_TYPE, calls G_get_d_raster_row(fd, (DCELL *) rast, row);
 *
 *  \param fd
 *  \param rast
 *  \param row
 *  \param data_type
 *  \return int
 */

int G_get_raster_row(int fd, void *buf, int row, RASTER_MAP_TYPE data_type)
{
    return get_map_row(fd, buf, row, data_type, 0, 1);
}

/*!
 * \brief 
 *
 * Reads a row
 * of raster data and leaves the NULL values intact. (As opposed to the
 * deprecated function <tt>G_get_map_row()</tt> which converts NULL values to
 * zero.) 
 * <b>NOTE.</b> When the raster map is old and null file doesn't exist, it is
 * assumed that all 0-cells are no-data. When map is floating point, uses quant
 * rules set explicitly by G_set_quant_rules() or stored in map's quant file to
 * convert floats to integers.
 *
 *  \param fd
 *  \param buf
 *  \param row
 *  \return int
 */

int G_get_c_raster_row(int fd, CELL *buf, int row)
{
    return G_get_raster_row(fd, buf, row, CELL_TYPE);
}

/*!
 * \brief 
 *
 * Read a row
 * from the raster map open on <em>fd</em> into the <tt>float</tt> array <em>fcell</em>
 * performing type conversions as necessary based on the actual storage type of
 * the map. Masking, resampling into the current region.  NULL-values are always
 * embedded in <tt>fcell</tt> (<em>never converted to a value</em>).
 *
 *  \param fd
 *  \param fcell
 *  \param row
 *  \return int
 */

int G_get_f_raster_row(int fd, FCELL *buf, int row)
{
    return G_get_raster_row(fd, buf, row, FCELL_TYPE);
}

/*!
 * \brief 
 *
 *  Same as
 * <tt>G_get_f_raster_row()</tt> except that the array <em>dcell</em> is <tt>double</tt>.
 *
 *  \param fd
 *  \param dcell
 *  \param row
 *  \return int
 */

int G_get_d_raster_row(int fd, DCELL *buf, int row)
{
    return G_get_raster_row(fd, buf, row, DCELL_TYPE);
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

static int open_null_read(int fd)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    char *name, *mapset, *dummy;
    int null_fd;
    char dir_name[200];

    if (fcb->null_file_exists == 0)
	return -1;

    if (fcb->reclass_flag)
    {
	name = fcb->reclass.name;
	mapset = fcb->reclass.mapset;
    }
    else
    {
	name = fcb->name;
	mapset = fcb->mapset;
    }
			 
    sprintf(dir_name, "cell_misc/%s", name);
    dummy = G_find_file(dir_name, NULL_FILE, mapset);

    if (!dummy)
    {
	/* G_warning("unable to find [%s]",path); */
	fcb->null_file_exists = 0;
	return -1;
    }

    G_free(dummy);
 
    null_fd = G_open_old(dir_name, NULL_FILE, mapset);
    if (null_fd < 0)
	return -1;

    if (null_fd >= MAXFILES)
    {
	gis_fd_close(null_fd);
	G_warning(_("Too many open raster files"));
	return -1;
    }

    fcb->null_file_exists = 1;
    return null_fd;
}

static int read_null_bits(
    int null_fd, unsigned char *flags, int row, int cols, int fd)
{
    std::int64_t offset;
    int size, R;

    if (compute_window_row(fd, row, &R) <= 0) 
    {
	G_init_null_bits(flags, cols);
	return 1;
    }

    if (null_fd < 0)
	return -1;

    size = G_null_bitstream_size(cols);
    offset = (std::int64_t) size * R;

    if (gis_fd_seek(null_fd, offset, 0) < 0)
    {
	G_warning(_("error reading null row %d"), R);
	return -1;
    }

    if (gis_fd_read(null_fd, flags, size) != size)
    {
	G_warning(_("error reading null row %d"), R);
	return -1;
    }
    return 1;
}

static void get_null_value_row_nomask(int fd, char *flags, int row)
{ 
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int i, j, null_fd;

    if (row > grass_window.rows || row < 0)
    {
	G_warning("[%s in %s] - read request for row %d is outside region",
		  fcb->name, fcb->mapset, row);
    }
          
    if ((fcb->min_null_row > row) || (fcb->min_null_row + NULL_ROWS_INMEM -1 < row))
	/* the null row row is not in memory */ 
    {
	/* read in NULL_ROWS_INMEM rows from null file 
	   so that the requested row is between fcb->min_null_row
	   and fcb->min_null_row + NULL_ROWS_INMEM */

	fcb->min_null_row = (row / NULL_ROWS_INMEM) * NULL_ROWS_INMEM;

	null_fd = open_null_read(fd);

	for (i= 0; i < NULL_ROWS_INMEM ; i++)
	{
	    /* grass_window.rows doesn't have to be a multiple of NULL_ROWS_INMEM */
	    if (i+fcb->min_null_row >= grass_window.rows)
		break;

	    if (read_null_bits(null_fd, fcb->null_work_buf, 
			       i+fcb->min_null_row, fcb->cellhd.cols, fd) < 0)
	    {
		if (fcb->map_type == CELL_TYPE)
		{
		    /*
		      If can't read null row, assume  that all map 0's are nulls 
		      use allocated gis_raster_state.mask_buf to read map row */
		    get_map_row_nomask(fd, (void *) gis_raster_state.mask_buf, i+fcb->min_null_row,
				       CELL_TYPE);
		    for (j = 0; j < grass_window.cols; j++)
		    {
			if (gis_raster_state.mask_buf[j] == 0)
			    flags[j] = 1;
			else
			    flags[j] = 0;
		    }
		}
		else /* fp map */
		{
		    /* if can't read null row, assume  that all data is valid */ 
		    G_zero(flags, sizeof(char) * grass_window.cols);
		    /* the flags row is ready now */
		}
	    } /*if no null file */
	    else
	    {
		/* copy null row to flags row translated by window column mapping */
		/* the fcb->NULL_ROWS[row-fcb->min_null_row] has grass_window.cols bits, */
		/* the fcb->null_work_buf has size fcb->cellhd.cols */
		for (j=0;j<grass_window.cols;j++)
		{
		    if (!fcb->col_map[j])
			flags[j] = 1;
		    else
			flags[j] = G_check_null_bit(fcb->null_work_buf,
						     fcb->col_map[j]-1, fcb->cellhd.cols);
		}
	    }
	    /* remember the null row for i for the future reference */
	 
	    /*bf-We should take of the size - or we get 
	      zeros running on their own after flags convertions -A.Sh.*/
	    const int size = G_null_bitstream_size(grass_window.cols) + 1;
	    fcb->NULL_ROWS[i] = static_cast<unsigned char *>(G_realloc(fcb->NULL_ROWS[i], size));
		
	    G_convert_01_flags(flags, fcb->NULL_ROWS[i], grass_window.cols);

	}  /* for loop */

	if (null_fd > 0)
	    gis_fd_close(null_fd);
    } /* row is not in memory */

    /* copy null file data translated by column mapping to user null row */
    /* the user requested flags row is of size grass_window.cols */
    G_convert_flags_01(flags, fcb->NULL_ROWS[row - fcb->min_null_row], grass_window.cols);
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

static void embed_mask(char *flags, int row)
{
    int i;

    if (gis_raster_state.auto_mask <= 0)
	return;

    if (get_map_row_nomask(gis_raster_state.mask_fd, gis_raster_state.mask_buf, row, CELL_TYPE) < 0)
	return;

    if (gis_raster_state.fileinfo[gis_raster_state.mask_fd].reclass_flag)
	do_reclass_int(gis_raster_state.mask_fd, gis_raster_state.mask_buf, 1);

    for (i = 0; i < grass_window.cols; i++)
	if (gis_raster_state.mask_buf[i] == 0)
	    flags[i] = 1;
}

static void get_null_value_row(int fd, char *flags, int row, int with_mask)
{
    get_null_value_row_nomask(fd, flags, row);

    if (with_mask)
	embed_mask(flags, row);
}

static int embed_nulls(
    int fd, void *buf, int row, RASTER_MAP_TYPE map_type,
    int null_is_zero, int with_mask)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    int i;

    /* this is because without null file the nulls can be only due to 0's
       in data row or mask */
    if (null_is_zero && !fcb->null_file_exists
	&& (gis_raster_state.auto_mask<=0 || !with_mask))
	return 1;

    get_null_value_row(fd, gis_raster_state.null_buf, row, with_mask);

    for (i = 0; i < grass_window.cols; i++)
    {
	/* also check for nulls which might be already embedded by quant
	   rules in case of fp map. */
	if (gis_raster_state.null_buf[i] || G_is_null_value(buf, map_type))
	{
	    /* G_set_[f/d]_null_value() sets it to 0 is the embedded mode
	       is not set and calls G_set_[f/d]_null_value() otherwise */
	    G_internal_set_null_value(buf, 1, null_is_zero, map_type);
	}
	buf = G_incr_void_ptr(buf, G_raster_size(map_type));
    }

    return 1;
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

int G_get_null_value_row(int fd, char *flags, int row)
{
    get_null_value_row(fd, flags, row, 1);
    return 1;
}
   
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
