#include <chrono>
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

namespace fs = std::filesystem;
fs::path png_output;
fs::path png_staging;

bool stage_png(const char *requested)
{
    std::error_code error;
    png_output = fs::absolute(requested && *requested ? requested : "map.png", error);
    if (error)
        return false;
    const std::string stamp =
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    const fs::path candidate = png_output.parent_path() / (".grass-png-" + stamp);
    if (!fs::create_directory(candidate, error))
        return false;
    png_staging = candidate;
    return true;
}

bool publish_png()
{
    std::error_code error;
    fs::directory_iterator end;
    for (fs::directory_iterator file(png_staging, error); !error && file != end;
         file.increment(error))
    {
        if (file->file_size(error) == 0 || error)
            continue;
        fs::rename(file->path(), png_output.parent_path() / file->path().filename(), error);
        if (error)
            break;
    }
    return !error;
}

void remove_png_staging()
{
    std::error_code error;
    if (!png_staging.empty())
        fs::remove_all(png_staging, error);
    png_staging.clear();
}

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

    if (!stage_png(std::getenv("GRASS_PNGFILE")))
        return -1;
    const std::string path = (png_staging / png_output.filename()).string();
    const std::string connection = "size=" + std::to_string(screen_right - screen_left) +
        "x" + std::to_string(screen_bottom - screen_top) + ":" + path;
    if (gopengks(stderr, 0) != GERROR_NONE)
    {
        remove_png_staging();
        return -1;
    }
    if (gopenws(workstation, connection.c_str(), GWSTYPE_PNG) != GERROR_NONE)
    {
        gclosegks();
        remove_png_staging();
        return -1;
    }
    if (gactivatews(workstation) != GERROR_NONE)
    {
        gclosews(workstation);
        gclosegks();
        remove_png_staging();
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
    const bool published = !deactivate && !close_workstation && !close_gks && publish_png();
    remove_png_staging();
    return published ? 0 : 1;
}

void Respond()
{
    // The PNG workstation writes a frame at clear or close. Updating it
    // only flushes the pending GKS primitives into the current picture.
    gupdatews(workstation, GPERFORM);
}

int Erase()
{
    return gclearws(workstation, GCONDITIONALLY) || !publish_png() ? 1 : 0;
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
