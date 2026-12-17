/* %W% %G% */
#include <cstdio>
#include <cstdint>
#include <limits>
#include "gis.h"

int
value (unsigned char *data, int n, int sflag)
{
    std::uint32_t v;
    int negative;

    if (negative = (sflag && (*data & 0200)))
    {
	v = *data++ & 0177;
    }
    else
    {
	v = *data++;
    }

    while (--n > 0)
	v = v * 256 + *data++;
/*
fprintf(stderr, "What!!!  V= %d\n", v);
    return negative ? -v : v;
*/
    if (v > static_cast<std::uint32_t>(std::numeric_limits<CELL>::max()))
        G_fatal_error("UTM sample exceeds the raster cell range");
    return static_cast<int>(v);
}
