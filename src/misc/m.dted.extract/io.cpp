#include <cstdlib>
#include "gis_fd.h"
#include "dma.h"

int seek_out (long offset)
{
    if (gis_fd_seek(outfd, offset, SEEK_SET) < 0)
    {
	char msg[100];

	snprintf(msg, sizeof(msg), "%s: can't seek", outname);
	error (msg,1);
	exit(1);
    }

    return 0;
}

int write_out (char *buf, int n)
{
    if (gis_fd_write(outfd, buf, n) != n)
    {
	char msg[100];

	snprintf(msg, sizeof(msg), "%s: can't write", outname);
	error (msg,1);
	exit(1);
    }

    return 0;
}
