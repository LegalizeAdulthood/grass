#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "segment.h"
#include "segment_internal.h"

int segment_pageout( SEGMENT *SEG,int i)
{
    if (segment_seek(SEG, SEG->scb[i].n, 0) < 0)
        return -1;
    if (segment_write (SEG->fd, SEG->scb[i].buf, SEG->size) != SEG->size)
    {
	G_warning ("segment_pageout: %s\n",strerror(errno));
	return -1;
    }
    SEG->scb[i].dirty = 0;
    return 1;
}
