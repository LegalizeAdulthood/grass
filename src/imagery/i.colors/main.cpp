#define GLOBAL
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <signal.h>
#include "raster.h"
#include "globals.h"
#include "local_proto.h"

[[noreturn]] static void quit(int status);
static int error(char *message, int fatal);

int main (int argc, char *argv[])
{
    G_gisinit (argv[0]);
    G_get_window (&window);

    interrupt_char = G_intr_char();
    tempfile1 = G_tempfile();
    tempfile2 = G_tempfile();

    if (R_open_driver() != 0)
        G_fatal_error("No graphics device selected");

    if (!I_ask_group_old ("", group.name))
	exit(0);
    if (!I_get_group_ref (group.name, &group.ref))
	exit(1);
    if (group.ref.nfiles <= 0)
    {
	fprintf (stderr, "Group [%s] contains no files\n", group.name);
	std::this_thread::sleep_for(std::chrono::seconds(3));
	exit(1);
    }
    I_read_group_colors (group.name, &group.ref);

    signal (SIGINT, quit);

    Init_graphics();

    G_set_error_routine (error);

    allocate_color_bars();
    display_title();
    display_color_assignment();
    draw_image(VIEW_IMAGE, 0);


/* go do the work */
    driver();

    quit(0);
}

static void quit (int n)
{
    R_close_driver();
    std::remove (tempfile1);
    std::remove (tempfile2);
    exit(n);
}

static int error(char *msg,int fatal)
{
    char buf[200];
    int x,y,button;

    Beep();
    if (fatal)
	snprintf (buf, sizeof(buf), "ERROR: %s", msg);
    else
	snprintf (buf, sizeof(buf), "WARNING: %s (click mouse to continue)", msg);
    Menu_msg (buf);

    if (fatal)
	quit(1);
    Mouse_pointer (&x, &y, &button);

    return 0;
}

int Beep (void)
{
    std::fputc('\a', stdout);
    std::fflush(stdout);

    return 0;
}
