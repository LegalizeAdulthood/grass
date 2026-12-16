#include <cstdio>
#include <memory>
#include "gis.h"
#include "local_proto.h"
#include "../report.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);

    char prompt[] = "";
    char name[256];
    char *mapset = G_ask_cell_old(prompt, name);
    if (!mapset)
        return 0;

    std::unique_ptr<char, decltype(&G_free)> path(G_tempfile(), G_free);
    FILE *report = fopen(path.get(), "w+");
    if (!report)
        G_fatal_error("Cannot create temporary report <%s>", path.get());

    int status = write_raster_report(report, name, mapset, false, false, false);
    if (!status)
        status = more_print(report);
    fclose(report);
    std::remove(path.get());
    return status;
}
