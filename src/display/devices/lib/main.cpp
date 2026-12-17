#include "config.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>

#include "gis.h"
#include "graph.h"
#include "driverlib.h"
#include "driver.h"
#include "pad.h"
#include "monitor_connection.h"

int NCOLORS;

int screen_left;
int screen_right;
int screen_bottom;
int screen_top;

int cur_x;
int cur_y;

double text_size_x;
double text_size_y;
double text_rotation;

static volatile sig_atomic_t stopping;

static void handle_sigterm(int signum)
{
    stopping = 1;
}

void monitor_request_shutdown()
{
    stopping = 1;
}

bool monitor_shutdown_requested()
{
    return stopping != 0;
}

int main(int argc, char *argv[])
{
    /* The calling syntax is as follows:
          monitor_name [-] "input_fifo output_fifo"

       The "-", if present, causes the monitor to run in foreground.
       Otherwise, once it has been determined that the monitor is not
       already running, we will fork and the parent will exit, so that
       the monitor is left running in background.  For more information,
       see the comments in Dstart_mon.c.
    */
    if (argc != 4)
    {
        fprintf(stderr, "Usage:  %s <name> [-] \"input_fifo output_fifo\"\n", argv[0]);
        return 1;
    }

    /* whoami */
    char *me = argv[1];
    const bool foreground = argv[2][0] == '-';
    int ready[2] = {-1, -1};
    if (!foreground)
    {
        if (pipe(ready) < 0)
            return 1;
        const int child = G_fork();
        if (child != 0)
        {
            close(ready[1]);
            /* Only advertise a running monitor once the child has initialized. */
            char status = 0;
            const bool started = child > 0 && read(ready[0], &status, 1) == 1 && status;
            close(ready[0]);
            if (!started)
                fprintf(stderr, "Unable to start monitor <%s>\n", me);
            return started ? 0 : 1;
        }
        close(ready[0]);
    }

#ifdef USE_G_SOCKS
    char *connpath = G_sock_get_fname(me);
#else
    char *connpath = argv[3];
#endif

    /* Syntax is all right.  Now we must check and see whether or not someone */
    /* (possibly another invocation of ourself) is using our socket/FIFOs.    */
    MonitorEndpoint endpoint(me, connpath);
    if (!endpoint.open())
    {
        /* Our socket/FIFOs are in use (or other error) */
        fprintf(stderr, "Unable to open connection for monitor <%s>\n", me);
        return 1;
    }

    /* initialize graphics */
    const char *width = getenv("GRASS_WIDTH");
    const char *height = getenv("GRASS_HEIGHT");
    screen_right = (width && atoi(width)) ? atoi(width) : DEF_WIDTH;
    screen_bottom = (height && atoi(height)) ? atoi(height) : DEF_HEIGHT;
    if (Graph_Set(argc, argv) < 0)
        return 1;

    /* Initialize color stuff */
    Color_table_fixed();

    struct sigaction handler = {};
    sigemptyset(&handler.sa_mask);
    handler.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &handler, nullptr);
    handler.sa_handler = handle_sigterm;
    sigaction(SIGTERM, &handler, nullptr);

    /* initialize the pads */
    if (!find_pad(""))
        create_pad("");    /* scratch pad */

    fprintf(stderr, "Graphics driver [%s] started\n", me);
    if (!foreground)
    {
        const char status = 1;
        if (write(ready[1], &status, 1) != 1)
            stopping = 1;
        close(ready[1]);
    }

    while (!monitor_shutdown_requested())   /* re-open upon EOF */
    {
        // Xlib can have queued events even when its socket is no longer readable.
        Do_work(0);
        if (monitor_shutdown_requested())
            break;
        int reader = -1;
        int writer = -1;
        if (!endpoint.accept(reader, writer))
        {
            if (!monitor_shutdown_requested())
                Do_work(0);
            continue;
        }
        if (dispatch_monitor_client(reader, writer, monitor_shutdown_requested))
            break;
    }

    return Graph_Close();
}
