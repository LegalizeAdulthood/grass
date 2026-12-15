#include "gis.h"
/*
 ***********************************************************
 *  G_getl(buf, n, fd)
 *     char *buf         buffer to receive read data
 *     int n             max num of bytes to read
 *     FILE *fd          file descriptor structure
 *
 *  does fgets() and removes trailing newline
 *  
 *  returns: 1 ok, 0 eof
 ************************************************************/

#include <stdio.h>
int G_getl ( char *buf, int n, FILE *fd)
{
    if (!fgets (buf, n, fd))
	return 0;

    char *end = buf;
    while (*end && *end != '\n')
        ++end;
    if (*end == '\n' && end != buf && end[-1] == '\r')
        --end;
    *end = '\0';

    return 1;
}
