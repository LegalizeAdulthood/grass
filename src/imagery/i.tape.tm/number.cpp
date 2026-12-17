#include "tape.h"
int
number (int start, int end)
{
    unsigned int n;

    if (start < 1 || end > tape.n || end < start || end - start >= 4)
        G_fatal_error("Invalid Thematic Mapper numeric field offset");
    n = 0;
    while (start <= end)
	n = n * 256 + tape.buf[start++];
    if (n > 2147483647u)
        G_fatal_error("Thematic Mapper numeric field is too large");
    return static_cast<int>(n);
}
