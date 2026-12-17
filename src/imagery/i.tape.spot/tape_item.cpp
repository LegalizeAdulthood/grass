#include "tape.h"
/* copy from tape buffer into 'buf' */

char *
tape_item (int start, int end)
{
    static char buf[100];
    char *b;

    b = buf;
    if (start < 1 || end > tape.n || end < start || end - start >= 99)
        G_fatal_error("Invalid SPOT header field offset");
    while (start <= end)
	*b++ = tape.buf[start++];
    *b = 0;
    return (buf);
}

void spot_append(char (&destination)[75], const char *suffix)
{
    const std::size_t current = strlen(destination);
    snprintf(destination + current, sizeof(destination) - current, "%s", suffix);
}
