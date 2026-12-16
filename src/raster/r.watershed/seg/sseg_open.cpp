#include "gis/gis_fd.h"
#include "gis.h"
#include <fcntl.h>
#include "segment.h"
#include "cseg.h"

int
seg_open (SSEG *sseg, int nrows, int ncols, int row_in_seg, int col_in_seg, int nsegs_in_memory, int size_struct)
{
	char	*filename;
	int	errflag;
	int 	fd;

	sseg->filename = NULL;
	sseg->fd       = -1;

	filename = G_tempfile ();
	if (-1 == (fd = gis_fd_open(filename, O_CREAT | O_TRUNC | O_WRONLY))) {
		G_warning ("seg_open(): unable to create segment file");
		G_free(filename);
		return -2;
	}
	if (0 > (errflag = segment_format (fd, nrows, ncols,
				row_in_seg, col_in_seg, size_struct)))
	{
		gis_fd_close(fd);
		std::remove(filename);		G_free(filename);
		if (errflag == -1) {
			G_warning ("seg_open(): could not write segment file");
			return -1;
		} else {
			G_warning ("seg_open(): illegal configuration parameter(s)");
			return -3;
		}
	}
	gis_fd_close(fd);
	if (-1 == (fd = gis_fd_open(filename, O_RDWR))) {
		std::remove(filename);		G_free(filename);
		G_warning ("seg_open(): unable to re-open segment file");
		return -4;
	}
	if (0 > (errflag = segment_init (&(sseg->seg), fd, nsegs_in_memory))) {
		gis_fd_close(fd);
		std::remove(filename);		G_free(filename);
		if (errflag == -1) {
			G_warning ("seg_open(): could not read segment file");
			return -5;
		} else {
			G_warning ("seg_open(): out of memory");
			return -6;
		}
	}
	sseg->filename = filename;
	sseg->fd       = fd;
	return 0;
}
