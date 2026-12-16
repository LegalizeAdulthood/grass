#include "gis/gis_fd.h"
#include "gis.h"
#include "segment.h"
#include "cseg.h"

int
seg_close (SSEG *sseg)
{
	segment_release (&(sseg->seg));
	gis_fd_close(sseg->fd);
	std::remove(sseg->filename);
	return 0;
}
