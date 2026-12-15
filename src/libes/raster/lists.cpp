#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "raster.h"

int _get_list ( char ***list, int *count)
{
    char **a = nullptr;
    int n;
    char *buf;

    *list = NULL;
    *count = 0;

    buf = _get_text_2 ();
    for (n = 0; *buf != 0 ; n++)
    {
        char **resized = static_cast<char **>(realloc(a, (n + 1) * sizeof(char *)));
        if (!resized)
        {
            R_pad_freelist(a, n);
            fprintf(stderr, "out of memory");
            return 0;
        }
        a = resized;
        const size_t length = strlen(buf) + 1;
        a[n] = static_cast<char *>(malloc(length));
        if (!a[n])
        {
            if (n == 0)
                free(a);
            else
                R_pad_freelist(a, n);
            fprintf(stderr, "out of memory");
            return 0;
        }
        memcpy(a[n], buf, length);
	buf = _get_text_2 ();
    }

    *list = a ;
    *count = n;

    return 1;
}

int R_pad_freelist ( char **list, int count)
{
    int i;

    if (count > 0)
    {
	for (i = 0; i < count; i++)
	    free (list[i]);
	free (list);
    }

    return 0;
}
