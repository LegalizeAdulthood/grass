#include <cstdlib>
#include <stdio.h>
#include <string.h>
#include "gis.h"

int input(char *buf, int capacity)
{
    if (!fgets(buf, capacity, stdin))
        exit(0);
    buf[strcspn(buf, "\r\n")] = '\0';
    G_strip (buf);
    if (strcmp (buf,"exit")==0) exit(0);

  return 0;
}
