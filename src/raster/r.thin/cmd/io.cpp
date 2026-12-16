/*
 * $Id$ */

/* Line thinning program */
/*   Input/output and file support functions */

/* Mike Baba */
/* DBA Systems */
/* Fairfax, Va */
/* Jan 1990 */

/* Jean Ezell */
/* US Army Corps of Engineers */
/* Construction Engineering Research Laboratory */
/* Modelling and Simulation Team */
/* Champaign, IL  61820 */
/* January - February 1988 */

/* Entry points: */
/*   get_a_row     get row from temporary work file */
/*   open_file     open input cell file and read it into work file */
/*   close_file    copy work file into new cell file */
/*   map_size      get size of map and its pad */

/* Global variables: */
/*   row_io        place to store pointer to row manager stuff */
/*   n_rows        number of rows in the work file (includes pads) */
/*   n_cols        number of columns in the work file (includes pads) */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <fcntl.h>
#include "gis.h"
#include "rowio.h"
#include "gis/gis_fd.h"
#include "local_proto.h"

#define PAD 2
#define MAX_ROW 7

/*extern int errno; */ /* included #include <errno.h> instead 1/2000*/
extern char *error_prefix;
static int n_rows, n_cols;
static int work_file = -1;
static char *work_file_name;
static ROWIO row_io;
static bool cache_ready = false;

void discard_work_file()
{
    if (cache_ready) {
        rowio_release(&row_io);
        cache_ready = false;
    }
    if (work_file >= 0) {
        gis_fd_close(work_file);
        work_file = -1;
    }
    if (work_file_name) {
        std::remove(work_file_name);
        G_free(work_file_name);
        work_file_name = nullptr;
    }
}

CELL *
get_a_row (int row)
{
	if (row < 0 || row >= n_rows)
		return(NULL);
	CELL *buffer = reinterpret_cast<CELL *>(rowio_get(&row_io, row));
	if (!buffer) {
	    discard_work_file();
	    G_fatal_error("Error reading thinning work file");
	}
	return buffer;
}

int put_a_row( int row, CELL *buf)
{
	/* rowio.h defines this withe 2nd argument as char * */
	if (rowio_put(&row_io, reinterpret_cast<char *>(buf), row) == 0) {
	    discard_work_file();
	    G_fatal_error("Error writing thinning work file");
	}

	return 0;
}

int read_row (int file, char *buf, int row, int buf_len)
{
	return gis_fd_seek(file, static_cast<std::int64_t>(row) * buf_len, SEEK_SET) >= 0 &&
	       gis_fd_read(file, buf, buf_len) == buf_len;
}

int write_row (int file, char *buf, int row, int buf_len)
{
	return gis_fd_seek(file, static_cast<std::int64_t>(row) * buf_len, SEEK_SET) >= 0 &&
	       gis_fd_write(file, buf, buf_len) == buf_len;
}

int open_file (char *name)
{
	char *mapset;
	int cell_file, buf_len;
	int i, row, col;
	char cell[256];
	CELL *buf;

	/* open cell file */
	snprintf(cell, sizeof(cell), "%s", name);
	char any_mapset[] = "";
	if ((mapset = G_find_cell2(cell, any_mapset)) == NULL)
	{
		fprintf(stderr,"%s:  open_file:  cell file %s not found\n",error_prefix,name);
	        discard_work_file();
		exit(-1);
	}
	if ((cell_file = G_open_cell_old(cell,mapset)) < 0)
	{
		fprintf(stderr,"%s:  open_file:  could not open cell file %s in %s\n",error_prefix,cell,mapset);
	        discard_work_file();
		exit(-1);
	}
	n_rows = G_window_rows();
	n_cols = G_window_cols();
	fprintf(stdout,"File %s -- %d rows X %d columns\n",name,n_rows,n_cols);
	n_cols += (PAD << 1);
	/* copy cell file into our read/write file */
	work_file_name = G_tempfile();

	/* create the file and then open it for read and write */
	if ((work_file = gis_fd_open(work_file_name, O_RDWR | O_CREAT | O_EXCL)) < 0)
	{
		fprintf(stderr,"%s:  open_file:  could not create temporary file %s\n",error_prefix,work_file_name);
		fprintf(stderr,"errno = %d\n",errno);
	        discard_work_file();
		exit(-1);
	}
	buf = (CELL *) G_malloc(buf_len = n_cols * sizeof(CELL));
	for (col = 0; col < n_cols; col++)
		buf[col] = 0;
	for (i = 0; i < PAD; i++)
	{
		if (gis_fd_write(work_file, buf, buf_len) != buf_len)
		{
			fprintf(stderr,"%s:  open_file:  error writing temporary file\n",error_prefix);
	                discard_work_file();
			exit(-1);
		}
	}
	for (row = 0; row < n_rows; row++)
	{
		if (G_get_map_row(cell_file,buf + PAD,row) < 0)
		{
			fprintf(stderr,"%s:  open_file:  error reading from %s in %s\n",error_prefix,cell,mapset);
	                discard_work_file();
			exit(-1);
		}
		if (gis_fd_write(work_file, buf, buf_len) != buf_len)
		{
			fprintf(stderr,"%s:  open_file:  error writing temporary file\n",error_prefix);
	                discard_work_file();
			exit(-1);
		}
	}
	for (col = 0; col < n_cols; col++)
		buf[col] = 0;
	for (i = 0; i < PAD; i++)
	{
		if (gis_fd_write(work_file, buf, buf_len) != buf_len)
		{
			fprintf(stderr,"%s:  open_file:  error writing temporary file\n",error_prefix);
	                discard_work_file();
			exit(-1);
		}
	}
	n_rows += (PAD << 1);
	G_free(buf);
	G_close_cell(cell_file);
	if (rowio_setup(&row_io, work_file, MAX_ROW, buf_len, read_row, write_row) < 0) {
	    discard_work_file();
	    G_fatal_error("Unable to cache thinning rows");
	}
	cache_ready = true;

	return 0;
}

int
close_file (char *name)
{
	int cell_file, row, k;
	int row_count, col_count, col;
	CELL *buf;

	if ((cell_file = G_open_cell_new(name)) < 0)
	{
		fprintf(stderr,"%s:  close_cell:  could not open output file %s\n",error_prefix,name);
	        discard_work_file();
		exit(-1);
	}
	row_count = n_rows - (PAD << 1);
	col_count = n_cols - (PAD << 1);
	fprintf(stdout,"Output file %d rows X %d columns\n",row_count,col_count);
	fprintf(stdout,"Window %d rows X %d columns\n",G_window_rows(),G_window_cols());
	for (row = 0, k = PAD; row < row_count; row++, k++)
	{
		buf = get_a_row(k);
		for (col = 0; col < n_cols; col++)
		{
		  if (buf[col] == 0)
			G_set_null_value(&buf[col],1,CELL_TYPE);
		}
		if (G_put_raster_row(cell_file, buf + PAD, CELL_TYPE) < 0) {
		    discard_work_file();
		    G_fatal_error("Error writing thinned raster row");
		}
	}
	const int status = G_close_cell(cell_file);
	discard_work_file();
	return status;
}

int
map_size (int *r, int *c, int *p)
{
	*r = n_rows;
	*c = n_cols;
	*p = PAD;

	return 0;
}
