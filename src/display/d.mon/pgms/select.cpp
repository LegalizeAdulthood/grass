/* select a monitor for graphics */

#include "raster.h"
#include "display.h"
#include <stdio.h>
#include <filesystem>
#include <stdlib.h>
#include "gis.h"
#include "monitors.h"

int
main (int argc, char *argv[])
{
	char command[1024];
	char name[128];

	if (argc != 2)
	{
		fprintf(stderr,"Usage:  %s monitor_name\n",argv[0]);
		exit(1);
	}

	G_gisinit (argv[0]);
    /* users objected to automatic release of current MONITOR
	sprintf (command, "%s/etc/mon.release -v", G_gisbase());
	system (command);
    */
	G_unsetenv ("MONITOR");

	struct MON_CAP *monitor = R_parse_monitorcap(MON_NAME, argv[1]);
	if (!monitor)
	{
		fprintf(stderr,"No such monitor as '%s'\n",argv[1]);
		exit(1);
	}

	const bool gks = std::filesystem::path(monitor->path).filename() == "GKS";
	G_free(monitor->name);

	/* change the environment variable */
	G_setenv_in_memory("MONITOR",argv[1]);

/* now try to run the monitor to see if it is running and to lock it
 * set the font
 * if no current frame create a full screen window.
 */
	/* Don't do anything else if connecting to the driver fails */
	if (R_open_driver() != 0)
	    exit(EXIT_FAILURE);
	char font[] = "romans";
	if (!gks)
	    R_font(font);

    if (D_get_cur_wind(name) != 0)
    {
        char defaultFrame[] = "full_screen";
        D_new_window(defaultFrame, R_screen_top(), R_screen_bot(),
                     R_screen_left(), R_screen_rite());
        D_set_cur_wind(defaultFrame);
    }

	R_close_driver();

	/* write the name to the .gisrc file */
	G_write_env();
	exit(0);
}
