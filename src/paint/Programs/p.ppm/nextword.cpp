#include <stdio.h>
#include "local_proto.h"

int 
nextword (char *word)
{
    while (1)
    {
	if (scanf("%1023s", word) != 1) return 0;
	if (*word != '#') return 1;
	if (!eol()) return 0;
    }
}

int 
eol (void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
		;
    return c == '\n';
}
