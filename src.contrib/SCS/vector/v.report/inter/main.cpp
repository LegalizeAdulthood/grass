#define GLOBAL
#include <cstdlib>
#include "global.h"

int
main (int argc, char *argv[])
{
    G_gisinit(argv[0]);

    stats_file = G_tempfile();
    report_file = G_tempfile();

    if (ask_layers() != 0)
        return EXIT_FAILURE;

    int status = 0;
    while (status == 0 && ask_units())
        status = run_report(1);

    remove(stats_file);
    remove(report_file);
    return status;
}
