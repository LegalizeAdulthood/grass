#include <gis/gis_fd.h>
#include <limits>
#include "local_proto.h"

int next_row_addr(int fd, std::int64_t *offset, int nbytes)
{
    /* Before 3.0, offsets used the native representation. */
    if (nbytes <= 0) {
        off_t address;
        if (gis_fd_read(fd, &address, sizeof(address)) != sizeof(address))
            return 0;
        *offset = address;
        return 1;
    }

    /* GRASS 3.0 writes offsets in big-endian order. */
    unsigned char bytes[256];
    if (nbytes > sizeof(bytes) || gis_fd_read(fd, bytes, nbytes) != nbytes)
        return 0;
    std::int64_t address = 0;
    for (int i = 0; i < nbytes; ++i) {
        if (address > (std::numeric_limits<std::int64_t>::max() - bytes[i]) / 256)
            return 0;
        address = address * 256 + bytes[i];
    }
    *offset = address;
    return 1;
}
