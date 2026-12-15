/*
 * $Id$
 *
 * Changed for truecolor 24bit support by
 * Roberto Flor/ITC-Irst, Trento, Italy
 * August 1999
 *
*/



/****************************************************************
 * start_mon - start a monitor running
 *
 * read $GISBASE/etc/monitorcap
 *
 * If the monitor can be started from any tty, it will be run in
 * background.  If not, i.e., if there is an entry in the monitorcap
 * file which forces the monitor to be started from a specific tty,
 * then the monitor will run in foreground.  To run the monitor in
 * background, we invoke it with only the fifo names as an argument.
 * To run it in foreground, "-" is the first argument and the fifo
 * names are the second.  When the monitor runs in background, the
 * fork is actually done in the monitor itself.  This prevents the
 * monitor startup message from appearing after the user gets his
 * prompt back.
 ****************************************************************/

#include "config.h"
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "raster.h"
#include "monitors.h"

#include "gis.h"

static int start_mon(char *name);

int main (int argc, char *argv[])
{
	if (argc != 2)
	{
		fprintf(stderr,"Usage:  %s monitor_name\n", argv[0]);
		return 1;
	}

	return start_mon(argv[1]);
}

static int start_mon(char *name)
{
	struct MON_CAP *mon;

	if ((mon = R_parse_monitorcap(MON_NAME,name)) == NULL)
		G_fatal_error("no such monitor '%s'", name);

    if (*mon->tty != '\0')
    {
        const char *terminal = ttyname(STDIN_FILENO);
        if (!terminal || strcmp(mon->tty, terminal) != 0)
            G_fatal_error("Error:  must start %s from %s\n You are on %s",
                          name, mon->where, terminal ? terminal : "(none)");
    }

	execl(	mon->path,
		mon->path,
		name,
		*mon->tty == '\0' ? "" : "-",
		mon->link,
		(char *) 0);

	perror("Could not execute monitor");
	return 1;
}
