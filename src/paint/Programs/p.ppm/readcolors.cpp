#include <stdio.h>
#include "local_proto.h"

int readcolors (
    unsigned char *red, unsigned char *grn,
    unsigned char *blu, int ncols, int max)
{
    /*int c; */

    if (max < 255)
    {
	while (ncols-- > 0)
	{
	    unsigned char channels[3];
	    if (fread(channels, 1, sizeof(channels), stdin) != sizeof(channels))
	        return -1;
	    *red++ = (channels[0] * 255) / max;
	    *grn++ = (channels[1] * 255) / max;
	    *blu++ = (channels[2] * 255) / max;
	    /*
	    c = getchar(); c = c * 255; c /= max; *red++ = c;
	    c = getchar(); c = c * 255; c /= max; *grn++ = c;
	    c = getchar(); c = c * 255; c /= max; *blu++ = c;
	    */
	}
    }
    else
    {
	while (ncols-- > 0)
	{
	    unsigned char channels[3];
	    if (fread(channels, 1, sizeof(channels), stdin) != sizeof(channels))
	        return -1;
	    *red++ = channels[0];
	    *grn++ = channels[1];
	    *blu++ = channels[2];
	}
    }

    return 0;
}
