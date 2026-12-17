#include <stdio.h>
#include "gis_terminal.h"

int put_output (char *buf, int fileoutput)
{

    if (fileoutput) fprintf (stdout,"%s", buf);
    if (gis_isatty(0) && !gis_isatty(1) && fileoutput)
	fprintf (stderr, "%s", buf);

    return 0;
}
