#include "gis/gis_fd.h"
#include "gis.h"
#include "cseg.h"

int
dseg_close (DSEG *dseg)
{
	segment_release (&(dseg->seg));
	gis_fd_close(dseg->fd);
	std::remove(dseg->filename);
	if (dseg->name)
	{
	    G_free (dseg->name);
	    dseg->name = NULL;
	}
	if (dseg->mapset)
	{
	    G_free (dseg->mapset);
	    dseg->mapset = NULL;
	}
	return 0;
}
