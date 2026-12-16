#define GLOBAL
#include <cstdio>
#include "global.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);

    stats_file = G_tempfile();
    report_file = G_tempfile();

    ask_layers();

    int status = run_report(0);
    while (!status && ask_units())
        status = run_report(1);

    std::remove(stats_file);
    std::remove(report_file);
    G_free(stats_file);
    G_free(report_file);
    return status;
}
