#include <stdio.h>
#include <string>
#include <vector>
#include "raster.h"
#include "gis.h"
#include "monitors.h"
#include "open.h"

struct Monitor
{
    std::string name;
    std::string comment;
};

int main(int argc, char *argv[])
{
    const char *current = G_getenv_optional("MONITOR");
    const std::string selected = current ? current : "";
    std::vector<Monitor> monitors;
    while (MON_CAP *cap = R_parse_monitorcap(MON_NEXT, nullptr))
    {
        monitors.push_back({cap->name, cap->comment});
        G_free(cap->name);
    }
    R_parse_monitorcap(MON_CLOSE, nullptr);

    const char *format = "%-15s %-30s %s\n";
    fprintf(stdout, format, "name", "description", "status");
    fprintf(stdout, format, "----", "-----------", "------");

    for (const Monitor &monitor : monitors)
    {
        G_setenv_in_memory("MONITOR", monitor.name.c_str());
        R_open_quiet();
        const char *status;

        switch (R_open_driver())
        {
        case OK:
            status = monitor.name == selected ? "running (selected)" : "running";
            R_close_driver();
            R_release_driver();
            break;
        case NO_RUN:
        case NO_MON:
            status = "not running";
            break;
        case LOCKED:
            status = "in use";
            break;
        default:
            status = "??";
            break;
        }                   /* switch */

        fprintf(stdout, format, monitor.name.c_str(), monitor.comment.c_str(), status);
    }
    return 0;
}
