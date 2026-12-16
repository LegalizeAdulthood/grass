#include <cstdint>
#include <limits>
#include "local_proto.h"

/* *****************************************************
*  Corrected, handles properly negative cell values now
*    Jacques Bouchard - bouchard@onera.fr 7/98
*
* *******************************************************/
int value(const unsigned char *data, int n, int sflag)
{
    std::int64_t v;

    v = *data++;
    if (sflag && v > 127) v -= 256;
    while (--n > 0) v = v * 256 + *data++;

    if (v > std::numeric_limits<CELL>::max())
        G_fatal_error("Input sample exceeds the range of a raster cell");
    return static_cast<CELL>(v);
}
