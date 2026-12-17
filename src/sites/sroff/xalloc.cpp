#include <stdio.h>
#include <stdlib.h>

char *xalloc (int n)
{
	char *s;

	if ((s = static_cast<char *>(malloc(n))))
		return (s);
	fprintf(stderr,"No memory\n");
	exit(-1);
}
