#include <stdio.h>
#include "gis_terminal.h"
#include "gis.h"
#include "local_proto.h"
extern FILE *tracefd;

int error (const char *a, const char *b, const char *c)
{
    char msg[2000];

    snprintf(msg, sizeof(msg), "%s%s%s : %s", a, *b?" ":"",b, c);

    if (tracefd != NULL
    && !(gis_isatty(fileno(tracefd)) && gis_isatty(fileno(stderr))))
	fprintf (tracefd, "## error: %s\n", c);

    if (gis_isatty(0))
	fprintf (stderr, "%s\n", msg);
    else
	G_fatal_error("%s", msg);
    reject();

    return 0;
}
