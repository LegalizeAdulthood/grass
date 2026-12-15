#include <stdio.h>
#include <string.h>
#include "local_proto.h"

int 
header (int *rows, int *cols, int *max)
{
    char word[1024];

    if (!nextword(word)) return 0;
    if (strcmp(word, "P6") != 0) return 0;

    if (!nextword(word) || sscanf (word, "%d", cols) != 1 || *cols < 1)
	return 0;
    if (!nextword(word) || sscanf (word, "%d", rows) != 1 || *rows < 1)
	return 0;
    if (!nextword(word) || sscanf (word, "%d", max) != 1 || *max < 1 || *max > 255)
	return 0;
    return eol();
}
