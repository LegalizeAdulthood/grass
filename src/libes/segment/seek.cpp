#include <stdio.h>
#include <string.h>
#include "segment.h"
#include "segment_internal.h"

int segment_seek(SEGMENT *SEG, int n, int index)
{
    const std::int64_t displacement =
        static_cast<std::int64_t>(n) * SEG->size + index;
    if (displacement < 0 || SEG->offset < 0 ||
        displacement > std::numeric_limits<std::int64_t>::max() - SEG->offset)
    {
        G_warning("segment_seek: invalid file offset\n");
        return -1;
    }
    if (segment_file_seek(SEG->fd, SEG->offset + displacement, SEEK_SET) < 0)
    {
        G_warning("segment_seek: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}
