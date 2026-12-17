#include "config.h"
#ifdef USE_MONITOR_NAMED_PIPES
#include "monitor_pipe.h"
#endif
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

#ifdef USE_MONITOR_NAMED_PIPES
#include <string>
#include "process_argument.h"
#else
#include <unistd.h>
#endif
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

#ifdef USE_MONITOR_NAMED_PIPES
    if (*mon->tty)
        G_fatal_error("Monitor <%s> requires a terminal", name);
    if (monitor_pipe_exists(name))
        G_fatal_error("Monitor <%s> is already running", name);

    const std::string program = std::string(mon->path) + ".exe";
    std::string command = process_argument(program.c_str()) + " " +
        process_argument(name) + " - " + process_argument(mon->link);
    STARTUPINFOA startup = {};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION child = {};
    if (!CreateProcessA(program.c_str(), command.data(), nullptr, nullptr, FALSE,
                        CREATE_NEW_PROCESS_GROUP | CREATE_NO_WINDOW,
                        nullptr, nullptr, &startup, &child))
    {
        fprintf(stderr, "Could not execute monitor <%s> (error %lu)\n", name, GetLastError());
        return 1;
    }
    CloseHandle(child.hThread);
    bool ready = false;
    const ULONGLONG deadline = GetTickCount64() + 5000;
    while (GetTickCount64() < deadline && WaitForSingleObject(child.hProcess, 20) == WAIT_TIMEOUT)
    {
        if (monitor_pipe_exists(name))
        {
            ready = true;
            break;
        }
    }
    if (!ready)
    {
        TerminateProcess(child.hProcess, 1);
        fprintf(stderr, "Could not start monitor <%s>\n", name);
    }
    CloseHandle(child.hProcess);
    return ready ? 0 : 1;
#else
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
#endif
}
