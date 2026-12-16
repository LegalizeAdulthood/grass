#include "gis/gis_fd.h"
#include "gis.h"
#include "cseg.h"

int cseg_close (CSEG *cseg)
{
	segment_release (&(cseg->seg));
	gis_fd_close(cseg->fd);
	std::remove(cseg->filename);
	G_free(cseg->filename);
	cseg->filename = nullptr;
	if (cseg->name)
	{
	    G_free (cseg->name);
	    cseg->name = NULL;
	}
	if (cseg->mapset)
	{
	    G_free (cseg->mapset);
	    cseg->mapset = NULL;
	}
	return 0;
}
