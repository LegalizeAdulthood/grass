#include <paint/protocol.h>
#include <stdio.h>
#include <stdlib.h>
#include "gis.h"
#include "interface.h"

int Pconnect (void)
{
    char *painter;
    char pgm[1024];
    char *argv[3];
    char transparent;

    painter = Ppainter_name();
    if (painter == NULL)
    {
	fprintf (stderr, "no PAINTER selected\n");
	exit(1);
    }
    sprintf (pgm,"%s/etc/paint/driver.shell", G_gisbase());

    char command[] = "driver.shell";
    argv[0] = command;
    argv[1] = painter;
    argv[2] = NULL;

    P_opendev (pgm, argv, painter);
    P_readdev (&transparent, 1);
    P_transparent (transparent);

    return 0;
}

int Pdisconnect (void)
{
    P_closedev();

    return 0;
}
