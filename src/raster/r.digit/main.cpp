/*
 *   Digitize a raster map on the screen image
 */

#include <cstdio>
#include <cstdlib>
#include "gis.h"
#include "raster.h"
#include "local_proto.h"

int main (int argc, char **argv)
{
	struct GModule *module;
    char *polyfile;
    char name[256];
    FILE *fd;
    int any;

/* Initialize the GIS calls */
    G_gisinit(argv[0]) ;

	module = G_define_module();
	module->description =
		"Interactive tool used to draw and save "
		"vector features on a graphics monitor using a pointing "
		"device (mouse).";

#ifdef DEBUG
    char debug_polyfile[] = "/tmp/r.digit.out";
    polyfile = debug_polyfile;
#else
    polyfile = G_tempfile();
#endif
    fd = fopen (polyfile, "w");
    if (fd == NULL)
    {
	perror (polyfile);
	exit(1);
    }

/* open the graphics and get it setup */
    if (R_open_driver() != 0)
        G_fatal_error("Unable to open the graphics monitor");
    setup_graphics();

/* Do the digitizing and record the output into the polyfile */
    any = digitize(fd) ;
    fclose (fd);

/* close the graphics */
    R_close_driver();


#ifdef DEBUG
    fprintf (stdout,"Output is in %s\n", polyfile);
    exit(0);
#endif

/* ask for a map name */
    int status = 0;
    if (any && get_map_name(name))
	status = create_map(name, polyfile);
    else
	fprintf (stdout,"No map created\n");
    std::remove(polyfile);
    G_free(polyfile);
    return status;
}
