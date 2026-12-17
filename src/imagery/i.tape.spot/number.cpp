/********************************************************/
/* NAME:	number					*/
/*							*/
/* FUNCTION:	retrieve int from current record	*/
/*							*/
/* USAGE:	number(start,end)			*/
/*							*/
/* INPUT:	"start":- starting byte position	*/
/*		"end":- ending byte position		*/
/*							*/
/* OUTPUT:	length of record			*/
/********************************************************/
#include "tape.h"
int
number (int start, int end)
{
    unsigned int n;

    if (start < 1 || end > tape.n || end < start || end - start >= 4)
        G_fatal_error("Invalid SPOT numeric field offset");
    n = 0;
    while (start <= end)
	n = n * 256 + tape.buf[start++];
    if (n > 2147483647u)
        G_fatal_error("SPOT numeric field is too large");
    return static_cast<int>(n);
}
