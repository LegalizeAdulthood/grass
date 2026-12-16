#include <stdio.h>
#include "local_proto.h"

int scan_int (const char *buf, int *n)
{
    char temp[2];

    *temp = 0;
    if (sscanf (buf, "%d%1s", n, temp) != 1)
	    return(0);
    return *temp == 0;
}
