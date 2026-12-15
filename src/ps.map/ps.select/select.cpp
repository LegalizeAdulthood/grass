#include "gis.h"
#include "local_proto.h"

int 
select_painter (char *name, int quiet)
{
    std::error_code error;

    if (!std::filesystem::is_regular_file(ps_devices(name), error))
    {
	G_unsetenv("PSPAINTER");
	fprintf(stderr, "** POSTSCRIPT PAINTER %s not found **\n", name);
	return 1;
    }
    G_setenv("PSPAINTER", name);
    if (!quiet) fprintf (stdout,"POSTSCRIPT PAINTER %s selected\n", name);
    return 0;
}
