#include "Paintlib.h"

#include <stdio.h>
#include <stdlib.h>

int Pnpixels(int *rows, int *cols)
{
    char *p;

    if (NULL==(p=getenv ("HEIGHT")) || sscanf(p,"%d",rows)!=1 || *rows<=0)
	*rows = 1000;
    if (NULL==(p=getenv ("WIDTH")) || sscanf(p,"%d",cols)!=1 || *cols<=0)
	*cols = 750;
    return 0;
}
