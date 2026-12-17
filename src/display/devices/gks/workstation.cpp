#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <string_view>
#include <gks/gks.h>
#include <gks/gkserror.h>
#include <gks/hershey_fonts.h>
#include "driver.h"
#include "driverlib.h"
#include "pad.h"

namespace
{
constexpr Gint workstation = 1;

bool init_frame()
{
    if (!create_pad("") || !create_pad("full_screen"))
        return false;
    const std::string bounds = std::to_string(screen_top) + " " +
        std::to_string(screen_bottom) + " " + std::to_string(screen_left) + " " +
        std::to_string(screen_right);
    PAD *scratch = find_pad("");
    PAD *frame = select_pad("full_screen");
    return append_item(scratch, "cur_w", "full_screen", 0) &&
        append_item(scratch, "time", "1", 0) &&
        append_item(frame, "time", "1", 0) &&
        append_item(frame, "d_win", bounds.c_str(), 0);
}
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
    char font[] = "romans";
    if (!init_frame() || Font_get(font))
    {
        Graph_Close();
        return -1;
    }
    return 0;
}

int Graph_Close()
{
    const int deactivate = gdeactivatews(workstation);
    const int close_workstation = gclosews(workstation);
    const int close_gks = gclosegks();
    return deactivate || close_workstation || close_gks ? 1 : 0;
}

int Font_get(char *filename)
{
    const std::string name = std::filesystem::path(filename).filename().string();
    if (name != "romans")
        return 1;
    Gasfs aspects = {};
    if (ginqasf(&aspects) != GERROR_NONE)
        return 1;
    aspects.tx_fp = GINDIVIDUAL;
    Gtxfp font = {GTXF_HERSHEY_FUTURAL, GP_STROKE};
    return gsetasf(&aspects) || gsettextfontprec(&font) ? 1 : 0;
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
