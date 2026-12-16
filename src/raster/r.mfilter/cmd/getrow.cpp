#include "gis/gis_fd.h"
#include "gis.h"
#include <stdlib.h>
#include "glob.h"
#include "local_proto.h"

int getmaprow (int fd, char *buf, int row, int len)
{
    if (G_get_map_row (fd, (CELL *)buf, row) < 0)
	exit(1);
    return 1;
}

int getrow (int fd, char *buf, int row, int len)
{
    const int file_row = direction > 0 ? row : nrows - row - 1;
    if (gis_fd_seek(fd, static_cast<std::int64_t>(file_row) * len, SEEK_SET) < 0 ||
        gis_fd_read(fd, buf, len) != len)
	G_fatal_error ("error reading temporary file");
    return 1;
}
