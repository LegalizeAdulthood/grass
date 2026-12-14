#include <stdio.h>
#include <string.h>
#include "segment.h"
#include "segment_internal.h"


/* SEG must have the following parms set
 *  fd (open for read and write)
 *  nrows, ncols, srows, scols, len
 *  nseg
 */
int segment_setup(SEGMENT *SEG)
{
    SEG->open = 0;

    SegmentLayout layout;
    if (SEG->nseg <= 0 ||
        !segment_layout(SEG->nrows, SEG->ncols, SEG->srows, SEG->scols, SEG->len,
                        layout))
    {
        G_warning("segment_setup: illegal segment file parameters\n");
        return -1;
    }

    if (!segment_set_binary(SEG->fd))
    {
        G_warning("segment_setup: %s\n", strerror(errno));
        return -1;
    }

    const std::int64_t offset = segment_file_seek(SEG->fd, 0, SEEK_CUR);
    if (offset < 0)
    {
        G_warning("segment_setup: %s\n", strerror(errno));
        return -1;
    }
    if (offset > std::numeric_limits<SEEK_OFFSET>::max() ||
        layout.data_size > std::numeric_limits<std::int64_t>::max() - offset)
    {
        G_warning("segment_setup: invalid file offset\n");
        return -1;
    }

    SEG->offset = static_cast<SEEK_OFFSET>(offset);
    SEG->spr = layout.segments_per_row;
    SEG->spill = SEG->ncols % SEG->scols;
    SEG->size = layout.size;

    if (SEG->nseg > INT_MAX / static_cast<int>(sizeof *SEG->scb))
        return -2;

    SEG->scb = static_cast<SEGMENT::SEGMENT_SCB *>(
        G_malloc(SEG->nseg * static_cast<int>(sizeof *SEG->scb)));
    if (SEG->scb == nullptr)
        return -2;

    for (int i = 0; i < SEG->nseg; ++i)
    {
        SEG->scb[i].buf = static_cast<char *>(G_malloc(SEG->size));
        if (SEG->scb[i].buf == nullptr)
        {
            for (int allocated = 0; allocated < i; ++allocated)
                G_free(SEG->scb[allocated].buf);
            G_free(SEG->scb);
            SEG->scb = nullptr;
            return -2;
        }
        SEG->scb[i].n = -1;  /* mark free */
        SEG->scb[i].dirty = 0;
        SEG->scb[i].age = 0;
    }
    SEG->cur = 0;
    SEG->open = 1;

    return 1;
}
