#include <cinttypes>
#include "local_proto.h"
#include <string.h>
#include <stdio.h>

int factors (FILE *fd, std::int64_t n, int div)
{
    std::int64_t m;
    std::int64_t x;
    char buf[64];
    int len, totlen;
    char fmt[30];


/* determine number of chars in largest factor that will be printed */
    sprintf (buf, "%" PRId64, n);
    len = strlen (buf);
    n /= div;

/* build printf format */
    sprintf (fmt, "%%%d" PRId64 " * %%-%d" PRId64, len, len);

/* find the factors */
    totlen = 0;
    for (m = 1;; m++)
    {
	if (n%m == 0)
	{
	    x = n/m;
	    if (x < m) break;
	    sprintf (buf, fmt, m, x) ;
	    len = strlen (buf) + 3;
	    if (totlen + len > 75)
	    {
		fprintf (fd, "\n");
		totlen = 0;
	    }
	    fprintf (fd, "%s   ", buf);
	    totlen += len;
	}
    }
    if (totlen) fprintf (fd, "\n");

    return 0;
}
