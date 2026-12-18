/***********************************************************
test: test the number of chars per line of the painter

	The user is prompted for the number of chars.
************************************************************/

#include <cstddef>
#include <stdio.h>
#include <stdlib.h>
#include "gis.h"
#include "Paintlib.h"

int nchars;
int ticks(int interval, char *characters);

int main (int argc, char *argv[])
{
    char buf[100];
    char *cbuf;

    G_gisinit(argv[0]);
    Pconnect();
    Plock();
    Popen();

    do
    {
	fprintf (stdout,"enter number of chars across printer: ");
        if (!fgets(buf, sizeof(buf), stdin))
        {
            Pclose();
            Pdisconnect();
            return 0;
        }

	nchars = atoi(buf);
    } while (nchars <= 0);

    fprintf (stdout,"%d chars\n",nchars);


    Palpha ();

    cbuf = static_cast<char *>(G_malloc(static_cast<std::size_t>(nchars) + 1));

    ticks (1000,cbuf) ; Ptext(cbuf);
    ticks (100,cbuf) ; Ptext(cbuf);
    ticks (10,cbuf); Ptext(cbuf);
    ticks (1,cbuf); Ptext(cbuf);

    G_free(cbuf);
    Pclose ();
    Pdisconnect ();

    exit(0);
}

int ticks (int n, char *cbuf)
{
    int r,d, c;

    for (c = 1; c <= nchars; c++)
    {
	if (c%n == 0)
	{
	    r = c / n;
	    d = r % 10;
	    if (d || c >= n)
		*cbuf++ = d + '0';
	    else
		*cbuf++ = ' ';
	}
	else
	    *cbuf++ = ' ';
    }
    *cbuf = 0;

    return 0;
}
