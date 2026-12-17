/************************************************************
* name
*    m.ll2u
*
* function
*    convert from latitude/longitude to utm
*
* usage
*    ll2u -z spheroid=name [zone=value] [input=file] [output=file]
*
*    if the zone is missing or specified as 0, it will be
*    computed from the longitude
*
* coordinates are read from input, format:
*         lon lat anything
*
* output for each input line is:
*         east west [zone] anything
*   [zone] is suppressed if -z specified
*
*  lon format is ddd:mm:ss{E|W}
*  lat format is dd:mm:ss{N|S}
*
*
* Note:
*   This program attempt to preserve as much of the input
*   in its orginal form as possible, replacing lon lat with east north.
*   This is accomplished by looking at the first 2 words in the input
*   line. If these two words both start with a digit, then this line
*   is assumed to contain a lon and a lat to be converted. Other
*   lines are simply copied to the output.
*
*   To deal with possible errors, two flags are provided
*     -o   other lines which do not have lon lat should
*          be identified (printed to stderr)
*     -w   lon lat lines in error should NOT be printed to stderr.
****************************************************************/
#include "utm_stream.h"

int main(int argc, char **argv)
{
    return run_utm(argc, argv, UtmDirection::from_geographic);
}
