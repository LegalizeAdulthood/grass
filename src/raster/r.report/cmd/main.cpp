#define GLOBAL
#include "global.h"

int
main (int argc, char *argv[])
{
	struct GModule *module;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Reports statistics for raster map layers.";

    parse_command_line (argc, argv);

    G_get_window (&window);

    if (get_stats(argv[0]))
        return 1;
    report();
    return ferror(stdout) ? 1 : 0;
}
