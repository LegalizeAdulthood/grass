/************************************************************
* name
*    m.u2ll
*
* function
*    convert from utm to latitude/longitude
*
*
* coordinates are read from input, format:
*
*       east northing anything
*
* output for each input line is:
*
*       lon lat anything
*
*  lon format is ddd:mm:ss{E|W}
*  lat format is dd:mm:ss{N|S}
*
* Note:
*   This program attempt to preserve as much of the input
*   in its orginal form as possible, replacing east north with lon lat.
*   This is accomplished by looking at the first 2 words in the input
*   line. If these two words both start with a digit, then this line
*   is assumed to contain a east and a north to be converted. Other
*   lines are simply copied to the output.
*
*   To deal with possible errors, two flags are provided
*     -o   other lines which do not have east north should
*          be identified (printed to stderr)
*     -w   east north lines in error should NOT be printed to stderr.
*
*   Other flags
*     -d  output format in decimal degrees
*     -s  zone on command line is southern hemisphere
*     -r  east,north is reversed - comes in as north,east
****************************************************************/

#include "utm_stream.h"

int main(int argc, char **argv)
{
    return run_utm(argc, argv, UtmDirection::to_geographic);
}
