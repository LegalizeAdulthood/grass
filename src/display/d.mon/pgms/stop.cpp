#include "config.h"
#ifdef USE_MONITOR_NAMED_PIPES
#include "monitor_pipe.h"
#endif
/* stop_mon - stop a running monitor */

#include <stdio.h>
#include <string.h>
#include "raster.h"
#include "gis.h"
#include "monitors.h"
#include "open.h"
#include <stdlib.h>

[[noreturn]] static void usage(const char *program);
static int stop_mon(char *name, int forced);

static char *me;

int
main (int argc, char *argv[])
{
    int forced;
    char *option;

    me = argv[0];
    forced = 0;
    while(argc > 1 && argv[1][0] == '-')
    {
	if (argv[1][1] == 0) usage (me);
	option = &argv[1][1];

	while (*option)
	{
	    switch (*option)
	    {
	    case 'f': forced = 1; break;
	    default:  fprintf (stderr, "%s: -%c ** unrecognized option\n",
		    me, *option);
		      usage (me);
	    }
	    option++;
	}
	argv++;
	argc--;
    }
    if (argc != 2)
	usage (me);
    return stop_mon(argv[1], forced);
}
static void
usage(const char *me)
{
    fprintf(stderr,"Usage: %s [-f] monitor_name\n", me);
    exit(1);
}

static int
stop_mon(char *name, int forced)
{
    char *cur;
    int unset;
    int result = 1;

    unset = 0;
    cur = G_getenv_optional("MONITOR");
    if (cur != NULL && strcmp (cur, name) == 0)
	unset = 1;
    G_setenv_in_memory("MONITOR",name);
    if (forced)
	R_release_driver();
    R_open_quiet();			/* call open_driver in quiet mode */
    switch (R_open_driver())
    {
    case OK:
    {
	    R_kill_driver();
#ifdef USE_MONITOR_NAMED_PIPES
	    const ULONGLONG deadline = GetTickCount64() + 5000;
	    while (monitor_pipe_exists(name) && GetTickCount64() < deadline)
	        Sleep(10);
	    if (monitor_pipe_exists(name))
	    {
	        fprintf(stderr, "Monitor '%s' did not stop\n", name);
	        break;
	    }
#endif
	    result = 0;
	    /*R_close_driver();*/
	    fprintf(stderr,"Monitor '%s' terminated\n",name);
	    break;
    }
    case NO_RUN:
	    fprintf(stderr,"Error - Monitor '%s' was not running\n",name);
	    break;
    case NO_MON:
	    fprintf(stderr,"Error - No such monitor as '%s'\n",name);
	    break;
    case LOCKED:
	    fprintf(stderr,"Error - Monitor '%s' in use by another user\n",name);
	    break;
    default:
	    fprintf(stderr,"Error - Locking mechanism failed\n");
	    break;
    }
    if (unset)
	G_unsetenv ("MONITOR");

    return result;
}
