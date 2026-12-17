#include "tape.h"
/* copy from tape buffer into 'buf' */

char *
tape_item (int start, int end)
{
    static char buf[100];
    char *b;

    b = buf;
    if (start < 1 || end > tape.n || end < start || end - start >= 99)
        G_fatal_error("Invalid Thematic Mapper header field offset");
    while (start <= end)
	*b++ = tape.buf[start++];
    *b = 0;
    return (buf);
}
