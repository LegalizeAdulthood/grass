#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>
#include <gks/gks.h>
#include <gks/gkserror.h>
#include "driver.h"
#include "driverlib.h"

namespace
{
constexpr Gint workstation = 1;
}

int Graph_Set(int argc, char *argv[])
{
    const char *requested = std::getenv("GRASS_GKS_WORKSTATION");
    if (requested && *requested && std::string_view(requested) != "png")
    {
        std::fprintf(stderr, "Unsupported GKS workstation <%s>\n", requested);
        return -1;
    }

    const char *file = std::getenv("GRASS_PNGFILE");
    const std::string path = file && *file ? file : "map.png";
    const std::string connection = "size=" + std::to_string(screen_right - screen_left) +
        "x" + std::to_string(screen_bottom - screen_top) + ":" + path;
    if (gopengks(stderr, 0) != GERROR_NONE)
        return -1;
    if (gopenws(workstation, connection.c_str(), GWSTYPE_PNG) != GERROR_NONE)
    {
        gclosegks();
        return -1;
    }
    if (gactivatews(workstation) != GERROR_NONE)
    {
        gclosews(workstation);
        gclosegks();
        return -1;
    }
    NCOLORS = 256;
    return 0;
}

int Graph_Close()
{
    const int deactivate = gdeactivatews(workstation);
    const int close_workstation = gclosews(workstation);
    const int close_gks = gclosegks();
    return deactivate || close_workstation || close_gks ? 1 : 0;
}

int can_do_float() { return 0; }
int reset_color(int index, int red, int green, int blue) { return 0; }
int color(int index) { return 0; }
int draw_line(int x1, int y1, int x2, int y2) { return 0; }
int Polygon_abs(int *x, int *y, int count) { return 0; }
int Get_location_with_box(int cx, int cy, int *x, int *y, int *button) { return 0; }
int Get_location_with_line(int cx, int cy, int *x, int *y, int *button) { return 0; }
int Get_location_with_pointer(int *x, int *y, int *button) { return 0; }
int Panel_save(char *name, int top, int bottom, int left, int right) { return 0; }
int Panel_restore(char *name) { return 0; }
int Panel_delete(char *name) { return 0; }
