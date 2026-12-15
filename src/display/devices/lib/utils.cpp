
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gis.h"
#include "utils.h"

char *
xalloc(void *buf, int *cur, int count, int len)
{
    if (*cur >= count)
        return static_cast<char *>(buf);
    if (*cur)
        buf = (char *) G_realloc((void *) buf, (size_t) (count * len));
    else
        buf = (char *) G_malloc((size_t) (count*len));
    *cur = count;
    if (buf != NULL)
        return static_cast<char *>(buf);
    fprintf(stderr, "Monitor: Out of Memory\n");
    exit(1);
}

char *
store(const char *s)
{
    char *buf;

    buf = (char *) G_malloc((size_t) (strlen(s) + 1));
    if (buf != NULL)
        strcpy(buf, s);
    return static_cast<char *>(buf);
}
