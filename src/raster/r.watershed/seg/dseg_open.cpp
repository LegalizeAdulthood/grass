#include "gis/gis_fd.h"
#include "gis.h"
#include <fcntl.h>
#include "segment.h"
#include "cseg.h"


int
dseg_open (DSEG *dseg, int srows, int scols, int nsegs_in_memory)
{
	char	*filename;
	int	errflag;
	int 	fd;

	dseg->filename = NULL;
	dseg->fd       = -1;
	dseg->name     = NULL;
	dseg->mapset   = NULL;

	filename = G_tempfile ();
	if (-1 == (fd = gis_fd_open(filename, O_CREAT | O_TRUNC | O_WRONLY)))
	{
		G_warning ("dseg_open(): unable to create segment file");
		G_free(filename);
		return -2;
	}
	if (0 > (errflag = segment_format (fd, G_window_rows(), G_window_cols(), srows, scols, sizeof(double))))
	{
		gis_fd_close(fd);
		std::remove(filename);		G_free(filename);
		if (errflag == -1)
		{
			G_warning ("dseg_open(): could not write segment file");
			return -1;
		}
		else
		{
			G_warning ("dseg_open(): illegal configuration parameter(s)");
			return -3;
		}
	}
	gis_fd_close(fd);
	if (-1 == (fd = gis_fd_open(filename, O_RDWR)))
	{
		std::remove(filename);		G_free(filename);
		G_warning ("dseg_open(): unable to re-open segment file");
		return -4;
	}
	if (0 > (errflag = segment_init (&(dseg->seg), fd, nsegs_in_memory)))
	{
		gis_fd_close(fd);
		std::remove(filename);		G_free(filename);
		if (errflag == -1)
		{
			G_warning ("dseg_open(): could not read segment file");
			return -5;
		}
		else
		{
			G_warning ("dseg_open(): out of memory");
			return -6;
		}
	}
	dseg->filename = filename;
	dseg->fd       = fd;
	return 0;
}
