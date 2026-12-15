#include <stdio.h>
#include <stdlib.h>

extern char *pgm;

char *
xalloc (int n)
{
    char *b;

    if ((b = static_cast<char *>(malloc(n))))
	return b;
    
    fprintf (stderr, "%s - out of memory\n", pgm);
    exit(1);
}
