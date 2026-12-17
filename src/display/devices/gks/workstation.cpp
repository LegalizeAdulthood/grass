#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <limits>
#include <new>
#include <utility>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "config.h"
#include <gks/config.h>
#include <gks/gks.h>
#include <gks/gkserror.h>
#include <gks/display_escapes.h>
#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <gks/win32.h>
#endif
#if defined(GKS_X11) && defined(USE_G_SOCKS)
#include <X11/Xlib.h>
#include <gks/x11.h>
#endif
#include "font_faces.h"
#include "colors.h"
#include "driver.h"
#include "driverlib.h"
#include "monitor_connection.h"
#include "pad.h"

namespace
{
constexpr Gint workstation = 1;
Gwstype workstation_type = GWSTYPE_PNG;

bool set_logical_extent()
{
    Gdisplayextent extent = {
        static_cast<Gfloat>(screen_right - screen_left),
        static_cast<Gfloat>(screen_bottom - screen_top)
    };
    Gescin in = {};
    in.workstation = {workstation, &extent, sizeof extent};
    Gint size = 0;
    return gescape(GESC_DISPLAY_SET_LOGICAL_EXTENT, &in, 0, nullptr, &size) == GERROR_NONE;
}

#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
HWND native_window = nullptr;
bool window_resized = false;

LRESULT CALLBACK monitor_window_proc(HWND window, UINT message, WPARAM wparam,
                                     LPARAM lparam, UINT_PTR id, DWORD_PTR context)
{
    if (message == WM_SIZE && wparam != SIZE_MINIMIZED)
        window_resized = true;
    if (message == WM_NCDESTROY)
    {
        RemoveWindowSubclass(window, monitor_window_proc, id);
        native_window = nullptr;
        monitor_request_shutdown();
    }
    return DefSubclassProc(window, message, wparam, lparam);
}

bool attach_win32_window()
{
    Gescin in = {};
    in.workstation = {workstation, nullptr, 0};
    Gwin32window handle = {};
    Gescout out = {};
    out.extension = &handle;
    Gint size = 0;
    if (gescape(GESC_WIN32_INQUIRE_WINDOW, &in, sizeof handle, &out, &size) ||
        !handle.window || !SetWindowSubclass(handle.window, monitor_window_proc, 1, 0))
        return false;

    native_window = handle.window;
    SetWindowTextW(native_window, L"GRASS GKS Win32");
    RECT bounds = {0, 0, screen_right - screen_left, screen_bottom - screen_top};
    const DWORD style = static_cast<DWORD>(GetWindowLongPtrW(native_window, GWL_STYLE));
    const DWORD extended = static_cast<DWORD>(GetWindowLongPtrW(native_window, GWL_EXSTYLE));
    return AdjustWindowRectEx(&bounds, style, FALSE, extended) &&
        SetWindowPos(native_window, nullptr, 0, 0, bounds.right - bounds.left,
                     bounds.bottom - bounds.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}
#endif

#if defined(GKS_X11) && defined(USE_G_SOCKS)
Gx11handles x11 = {};
Atom wm_protocols = None;
Atom wm_delete_window = None;

bool inquire_x11(Gx11handles &handles)
{
    Gescin in = {};
    in.workstation = {workstation, nullptr, 0};
    Gescout out = {};
    out.extension = &handles;
    Gint size = 0;
    return gescape(GESC_X11_INQUIRE_HANDLES, &in, sizeof handles, &out, &size) == GERROR_NONE;
}

bool attach_x11_window()
{
    if (!inquire_x11(x11) || !x11.display || !x11.window)
        return false;
    wm_protocols = XInternAtom(x11.display, "WM_PROTOCOLS", False);
    wm_delete_window = XInternAtom(x11.display, "WM_DELETE_WINDOW", False);
    XStoreName(x11.display, x11.window, "GRASS GKS X11");
    if (!XSetWMProtocols(x11.display, x11.window, &wm_delete_window, 1))
        return false;
    XResizeWindow(x11.display, x11.window,
                  screen_right - screen_left, screen_bottom - screen_top);
    XSync(x11.display, False);
    return true;
}
#endif

constexpr Gint screen_transform = 1;

class ScreenCoordinates
{
public:
    Gpoint world(Gfloat x, Gfloat y) const
    {
        return {x - screen_left, screen_bottom - 1.0f - y};
    }

    Gpoint screen(const Gpoint &point) const
    {
        return {point.x + screen_left, screen_bottom - 1.0f - point.y};
    }

    Gpoint normalized(Gfloat x, Gfloat y) const
    {
        const Gpoint position = world(x, y);
        return {position.x / scale, position.y / scale};
    }

    Gpoint screen(const Gloc &location) const
    {
        // GKS returns identity-transform NDC outside the current frame.
        const Gpoint world_position = location.transform == screen_transform
            ? location.position
            : Gpoint{location.position.x * scale, location.position.y * scale};
        return screen(world_position);
    }

    bool configure()
    {
        width = static_cast<Gfloat>(screen_right - screen_left - 1);
        height = static_cast<Gfloat>(screen_bottom - screen_top - 1);
        scale = std::max(width, height);
        if (width <= 0 || height <= 0)
            return false;

        Glimit workstation_window = {0, width / scale, 0, height / scale};
        return gsetwswindow(workstation, &workstation_window) == GERROR_NONE &&
            set_clip(screen_top, screen_bottom, screen_left, screen_right);
    }

    bool set_clip(int top, int bottom, int left, int right)
    {
        top = std::max(top, screen_top);
        bottom = std::min(bottom, screen_bottom);
        left = std::max(left, screen_left);
        right = std::min(right, screen_right);
        clip_top = top;
        clip_bottom = bottom;
        clip_left = left;
        clip_right = right;
        drawable = top < bottom && left < right;
        if (!drawable)
            return true;

        const Gpoint lower = world(static_cast<Gfloat>(left), static_cast<Gfloat>(bottom - 1));
        const Gpoint upper = world(static_cast<Gfloat>(right - 1), static_cast<Gfloat>(top));
        // Pixel-centered clipping permits a frame one pixel wide or tall.
        Glimit window = {std::max(0.0f, lower.x - 0.49f),
                         std::min(width, upper.x + 0.49f),
                         std::max(0.0f, lower.y - 0.49f),
                         std::min(height, upper.y + 0.49f)};
        Glimit viewport = {window.xmin / scale, window.xmax / scale,
                           window.ymin / scale, window.ymax / scale};
        return gsetwindow(screen_transform, &window) == GERROR_NONE &&
            gsetviewport(screen_transform, &viewport) == GERROR_NONE &&
            gselntran(screen_transform) == GERROR_NONE && gsetclip(GCLIP) == GERROR_NONE;
    }

    int clip_segment(double *x, double *y, double *previous_x, double *previous_y) const
    {
        if (!drawable)
            return 1;
        return clip(clip_top, clip_bottom - 1, clip_left, clip_right - 1,
                    x, y, previous_x, previous_y);
    }

    bool drawable = false;

private:
    int clip_top = 0;
    int clip_bottom = 0;
    int clip_left = 0;
    int clip_right = 0;
    Gfloat width = 0;
    Gfloat height = 0;
    Gfloat scale = 0;
};

ScreenCoordinates coordinates;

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

using Rgb = std::array<int, 3>;
constexpr Rgb standard_rgb[MAX_COLOR_NUM + 1] = {
    {255, 255, 255}, {255, 0, 0}, {255, 128, 0}, {255, 255, 0},
    {0, 255, 0}, {0, 0, 255}, {0, 128, 255}, {255, 0, 255},
    {255, 255, 255}, {0, 0, 0}, {175, 175, 175}, {180, 77, 25},
    {255, 0, 128}, {100, 128, 255}
};

// Keep a device index's RGB value fixed until the current picture is
// emitted. PNG resolves recorded primitives against the current table.
std::vector<Rgb> device_colors;
bool monochrome = false;

bool init_palette()
{
    Gcofac colors = {};
    Gint available = 0;
    if (ginqcolorfacil(workstation_type, 0, &available, &colors) != GERROR_NONE || colors.colors < 2)
        return false;
    monochrome = colors.colors == 2;
    // Keep GRASS's logical palette available for indexed raster clients.
    NCOLORS = monochrome ? 256 : colors.colors;
    if (monochrome)
    {
        device_colors = {{0, 0, 0}, {255, 255, 255}};
        return true;
    }
    if (colors.colors <= MAX_COLOR_NUM)
        return false;

    device_colors.assign(std::begin(standard_rgb), std::end(standard_rgb));
    const char *background = std::getenv("GRASS_BACKGROUNDCOLOR");
    unsigned int rgb_value = 0;
    if (workstation_type == GWSTYPE_PNG && background &&
        std::sscanf(background, "%x", &rgb_value) == 1)
    {
        device_colors[0] = {static_cast<int>((rgb_value >> 16) & 255),
                            static_cast<int>((rgb_value >> 8) & 255),
                            static_cast<int>(rgb_value & 255)};
    }
    for (int index = 0; index <= MAX_COLOR_NUM; ++index)
    {
        const Rgb &rgb = device_colors[index];
        Gcobundl color_value = {rgb[0] / 255.0f, rgb[1] / 255.0f, rgb[2] / 255.0f};
        if (gsetcolorrep(workstation, index, &color_value) != GERROR_NONE)
            return false;
    }
    return true;
}

std::unordered_map<int, Rgb> fixed_colors;
std::unordered_map<int, Rgb> floating_colors;
std::array<Rgb, 256> rgb_ramp = [] {
    std::array<Rgb, 256> levels = {};
    for (int level = 0; level < 256; ++level)
        levels[level] = {level, level, level};
    return levels;
}();
int color_mode = FIXED;
int color_offset = 0;
int active_color = BLACK;

int floating_slot(int number)
{
    const int slots = NCOLORS - MAX_COLOR_NUM - 1;
    return number < 0 || slots <= 0 ? -1 :
        static_cast<int>((static_cast<long long>(color_offset) + number) % slots);
}

int device_color(const Rgb &rgb)
{
    const std::vector<Rgb>::const_iterator found =
        std::find(device_colors.cbegin(), device_colors.cend(), rgb);
    if (found != device_colors.cend())
        return static_cast<int>(found - device_colors.cbegin());

    const int next = static_cast<int>(device_colors.size());
    if (!monochrome && next < NCOLORS)
    {
        Gcobundl color_value = {rgb[0] / 255.0f, rgb[1] / 255.0f, rgb[2] / 255.0f};
        if (gsetcolorrep(workstation, next, &color_value) != GERROR_NONE)
            return 0;
        device_colors.push_back(rgb);
        return next;
    }

    int closest = 0;
    int distance = 3 * 256 * 256;
    for (int index = 0; index < next; ++index)
    {
        const Rgb &candidate = device_colors[index];
        const int red = candidate[0] - rgb[0];
        const int green = candidate[1] - rgb[1];
        const int blue = candidate[2] - rgb[2];
        const int current = red * red + green * green + blue * blue;
        if (current < distance)
        {
            distance = current;
            closest = index;
        }
    }
    return closest;
}

bool use_legacy_strokes = false;

template<typename Visible, typename Lookup>
int draw_raster_row(int count, int height, Visible visible, Lookup lookup)
{
    if (count <= 0 || height <= 0 || !coordinates.drawable)
        return 0;

    std::array<Gint, 512> indices;
    int column = 0;
    while (column < count)
    {
        if (!visible(column))
        {
            ++column;
            continue;
        }
        const int start = column;
        Guint size = 0;
        while (column < count && size < indices.size() && visible(column))
            indices[size++] = lookup(column++);

        // GKS cell arrays have half-open bounds. Use a half-pixel bias
        // so conversion through NDC cannot push a row across a sample.
        const Gfloat left = static_cast<Gfloat>(cur_x) + start - 0.5f;
        const Gfloat right = static_cast<Gfloat>(cur_x) + column - 0.5f;
        const Gfloat top = static_cast<Gfloat>(cur_y) - 0.5f;
        Grect rectangle = {coordinates.world(left, top),
                           coordinates.world(right, top + height)};
        Gidim dimensions = {size, 1};
        const int result = gcellarray(&rectangle, &dimensions, indices.data());
        if (result != GERROR_NONE)
            return result;
    }
    return 0;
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
    const char *override = std::getenv("GRASS_GKS_WORKSTATION");
    const std::string_view requested = override && *override ? override : argv[3];
    std::string connection;
    if (requested == "png" || requested.empty())
    {
        if (!stage_png(std::getenv("GRASS_PNGFILE")))
            return -1;
        const std::string path = (png_staging / png_output.filename()).string();
        connection = "size=" + std::to_string(screen_right - screen_left) +
            "x" + std::to_string(screen_bottom - screen_top) + ":" + path;
    }
#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
    else if (requested == "win32")
        workstation_type = GWSTYPE_WIN32;
#endif
#if defined(GKS_X11) && defined(USE_G_SOCKS)
    else if (requested == "x11")
        workstation_type = GWSTYPE_X11;
#endif
    else
    {
        std::fprintf(stderr, "Unsupported GKS workstation <%.*s>\n",
                     static_cast<int>(requested.size()), requested.data());
        return -1;
    }

    if (gopengks(stderr, 0) != GERROR_NONE)
    {
        remove_png_staging();
        return -1;
    }
    if (gopenws(workstation, connection.c_str(), workstation_type) != GERROR_NONE)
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
#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
    if (workstation_type == GWSTYPE_WIN32 && !attach_win32_window())
    {
        Graph_Close();
        return -1;
    }
#endif
#if defined(GKS_X11) && defined(USE_G_SOCKS)
    if (workstation_type == GWSTYPE_X11 && !attach_x11_window())
    {
        Graph_Close();
        return -1;
    }
#endif
    char font[] = "romans";
    Gasfs aspects = {};
    if (ginqasf(&aspects) != GERROR_NONE)
    {
        Graph_Close();
        return -1;
    }
    aspects.mk_type = GINDIVIDUAL;
    aspects.ln_color = GINDIVIDUAL;
    aspects.mk_color = GINDIVIDUAL;
    aspects.fl_color = GINDIVIDUAL;
    aspects.tx_color = GINDIVIDUAL;
    aspects.fl_inter = GINDIVIDUAL;
    if (gsetasf(&aspects) || gsetmarkertype(GMK_DOT) || gsetfillstyle(GSOLID) ||
        (workstation_type != GWSTYPE_PNG && !set_logical_extent()) ||
        !coordinates.configure() || !init_palette() || Standard_color(BLACK) ||
        !init_frame() || Font_get(font) || Text_size(12, 12))
    {
        Graph_Close();
        return -1;
    }
    Do_work(0);
    return 0;
}

int Graph_Close()
{
#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
    if (native_window)
        RemoveWindowSubclass(native_window, monitor_window_proc, 1);
#endif
    const int deactivate = gdeactivatews(workstation);
    const int close_workstation = gclosews(workstation);
    const int close_gks = gclosegks();
    const bool published = !deactivate && !close_workstation && !close_gks &&
        (workstation_type != GWSTYPE_PNG || publish_png());
    remove_png_staging();
    return published ? 0 : 1;
}

void Respond()
{
    // The PNG workstation writes a frame at clear or close. Updating it
    // only flushes the pending GKS primitives into the current picture.
    gupdatews(workstation, GPERFORM);
}

#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
void Do_work(int opened)
{
    if (native_window && window_resized)
    {
        window_resized = false;
        Respond();
    }
}
#elif defined(GKS_X11) && defined(USE_G_SOCKS)
int Work_stream()
{
    return x11.display ? ConnectionNumber(x11.display) : -1;
}

void Do_work(int opened)
{
    if (!x11.window)
        return;

    XEvent event;
    while (XCheckTypedWindowEvent(x11.display, x11.window, ClientMessage, &event))
    {
        if (event.xclient.message_type == wm_protocols && event.xclient.format == 32 &&
            static_cast<Atom>(event.xclient.data.l[0]) == wm_delete_window)
        {
            monitor_request_shutdown();
            return;
        }
    }
    // GKS presents on exposure and regenerates retained output after resize.
    if (XPending(x11.display))
    {
        Respond();
        Gx11handles current = {};
        if (!inquire_x11(current) || !current.window)
        {
            x11 = {};
            monitor_request_shutdown();
        }
    }
}
#endif

int Erase()
{
    const Rgb background = static_cast<std::size_t>(active_color) < device_colors.size()
        ? device_colors[active_color] : device_colors[0];
    if (gclearws(workstation, GCONDITIONALLY) ||
        (workstation_type == GWSTYPE_PNG && !publish_png()))
        return 1;

    if (monochrome)
        return color(0);

    device_colors.resize(MAX_COLOR_NUM + 1);
    device_colors[0] = background;
    Gcobundl value = {background[0] / 255.0f, background[1] / 255.0f,
                     background[2] / 255.0f};
    if (gsetcolorrep(workstation, 0, &value) != GERROR_NONE)
        return 1;
    return color(0);
}

int Set_window(int top, int bottom, int left, int right)
{
    return coordinates.set_clip(top, bottom, left, right) ? 0 : 1;
}

int window_clip(double *x, double *y, double *previous_x, double *previous_y)
{
    return coordinates.clip_segment(x, y, previous_x, previous_y);
}

int Font_get(char *filename)
{
    const std::string name = std::filesystem::path(filename).filename().string();
    const GrassGksFont *face = std::find_if(std::begin(gks_font_faces),
        std::end(gks_font_faces), [&name](const GrassGksFont &font) {
            return font.name == name;
        });
    if (face == std::end(gks_font_faces))
    {
        if (name != "cyrilc" && name != "greekc" && name != "greekcs" &&
            name != "greekp" && name != "greeks")
            return 1;
        use_legacy_strokes = init_font(filename) == 0;
        return use_legacy_strokes ? 0 : 1;
    }
    use_legacy_strokes = false;
    Gasfs aspects = {};
    if (ginqasf(&aspects) != GERROR_NONE)
        return 1;
    aspects.tx_fp = GINDIVIDUAL;
    aspects.tx_exp = GINDIVIDUAL;
    Gtxfp font = {face->font, GP_STROKE};
    Gtxalign alignment = {GAH_LEFT, GAV_BASE};
    return gsetasf(&aspects) || gsettextfontprec(&font) ||
        gsettextalign(&alignment) ? 1 : 0;
}

int Text_size(int width, int height)
{
    text_size_x = width;
    text_size_y = height;
    if (width <= 0 || height <= 0)
        return 0;
    return gsetcharheight(static_cast<Gfloat>(height)) ||
        gsetcharexpan(static_cast<Gfloat>(width) / height) ? 1 : 0;
}

int Text_rotation(double degrees)
{
    text_rotation = degrees;
    constexpr double radians_per_degree = 0.017453292519943295;
    const double angle = degrees * radians_per_degree;
    Gpoint up = {static_cast<Gfloat>(-std::sin(angle)), static_cast<Gfloat>(std::cos(angle))};
    return gsetcharup(&up);
}

int Text(char *text)
{
    if (!*text || !coordinates.drawable || text_size_x <= 0 || text_size_y <= 0)
        return 0;
    if (use_legacy_strokes)
        return soft_text(cur_x, cur_y, text_size_x / 25, text_size_y / 25, text_rotation, text);
    Gpoint position = coordinates.world(cur_x, cur_y);
    return gtext(&position, text);
}

int Get_text_box(char *text, int *top, int *bottom, int *left, int *right)
{
    *top = *bottom = cur_y;
    *left = *right = cur_x;
    if (!*text || text_size_x <= 0 || text_size_y <= 0)
        return 0;
    Gpoint position = coordinates.world(cur_x, cur_y);
    if (use_legacy_strokes)
    {
        soft_text_ext(cur_x, cur_y, text_size_x / 25, text_size_y / 25, text_rotation, text);
        return get_text_ext(top, bottom, left, right);
    }
    Gextent extent = {};
    const int status = ginqtextextent(workstation, &position, text, &extent);
    if (status != GERROR_NONE)
        return status;

    const Gpoint corners[] = {extent.corner_1, extent.corner_2,
                              extent.corner_3, extent.corner_4};
    const Gpoint first = coordinates.screen(corners[0]);
    Gfloat xmin = first.x;
    Gfloat xmax = first.x;
    Gfloat ymin = first.y;
    Gfloat ymax = first.y;
    for (const Gpoint &corner : corners)
    {
        const Gpoint point = coordinates.screen(corner);
        xmin = std::min(xmin, point.x);
        xmax = std::max(xmax, point.x);
        ymin = std::min(ymin, point.y);
        ymax = std::max(ymax, point.y);
    }
    *top = static_cast<int>(std::floor(ymin));
    *bottom = static_cast<int>(std::ceil(ymax));
    *left = static_cast<int>(std::floor(xmin));
    *right = static_cast<int>(std::ceil(xmax));
    return 0;
}

int Color_table_fixed()
{
    color_mode = FIXED;
    return 0;
}

int Color_table_float()
{
    color_mode = FLOAT;
    color_offset = 0;
    floating_colors.clear();
    return 0;
}

int get_table_type() { return color_mode; }
int get_max_std_colors() { return MAX_COLOR_NUM + 1; }
int get_color_offset() { return color_offset; }

int Color_offset(int offset)
{
    color_offset = std::clamp(offset, 0, NCOLORS - get_max_std_colors());
    return 0;
}

int Reset_color(unsigned char red, unsigned char green, unsigned char blue, int number)
{
    if (color_mode == FIXED)
        fixed_colors[number] = {red, green, blue};
    else if (const int slot = floating_slot(number); slot >= 0)
        floating_colors[slot] = {red, green, blue};
    return 0;
}

int Reset_colors(int min, int max, unsigned char *red, unsigned char *green,
                 unsigned char *blue)
{
    for (long long index = min; index <= max; ++index)
    {
        const std::size_t i = static_cast<std::size_t>(index - min);
        Reset_color(red[i], green[i], blue[i], static_cast<int>(index));
    }
    return 0;
}

int _get_color_index(int number)
{
    if (color_mode == FIXED)
    {
        const std::unordered_map<int, Rgb>::const_iterator found = fixed_colors.find(number);
        if (found != fixed_colors.end())
            return device_color(found->second);
        if (number < 0 || number > MAX_COLOR_NUM)
            return 0;
        return monochrome ? device_color(standard_rgb[number]) : number;
    }
    const std::unordered_map<int, Rgb>::const_iterator found =
        floating_colors.find(floating_slot(number));
    return found == floating_colors.end() ? 0 : device_color(found->second);
}

int Color(int number)
{
    return color(_get_color_index(number));
}

int _get_lookup_for_color(int red, int green, int blue)
{
    return device_color({red / 51 * 51, green / 51 * 51, blue / 51 * 51});
}

int RGB_color(unsigned char red, unsigned char green, unsigned char blue)
{
    return color(device_color({red, green, blue}));
}

int color(int index)
{
    if (index < 0 || index >= static_cast<int>(device_colors.size()))
        return 1;
    if (gsetlinecolorind(index) || gsetmarkercolorind(index) ||
        gsetfillcolorind(index) || gsettextcolorind(index))
        return 1;
    active_color = index;
    return 0;
}

int Standard_color(int number)
{
    if (number < 0 || number > MAX_COLOR_NUM)
        return 1;
    return color(monochrome ? device_color(standard_rgb[number]) : number);
}
int draw_line(int x1, int y1, int x2, int y2)
{
    if (!coordinates.drawable)
        return 0;
    Gpoint points[] = {coordinates.world(x1, y1), coordinates.world(x2, y2)};
    return gpolyline(2, points);
}
int Polydots_abs(int *x, int *y, int count)
{
    if (count <= 0)
        return 0;
    Move_abs(x[count - 1], y[count - 1]);
    if (!coordinates.drawable)
        return 0;
    std::vector<Gpoint> points;
    points.reserve(count);
    for (int i = 0; i < count; ++i)
        points.push_back(coordinates.world(x[i], y[i]));
    return gpolymarker(count, points.data());
}

int Polydots_rel(int *x, int *y, int count)
{
    for (int i = 0; i < count; ++i)
    {
        Move_rel(x[i], y[i]);
        x[i] = cur_x;
        y[i] = cur_y;
    }
    return Polydots_abs(x, y, count);
}

int Polygon_abs(int *x, int *y, int count)
{
    if (count < 3 || !coordinates.drawable)
        return 0;
    std::vector<Gpoint> points;
    points.reserve(count);
    for (int i = 0; i < count; ++i)
        points.push_back(coordinates.world(x[i] - 0.5f, y[i] - 0.5f));
    return gfillarea(count, points.data());
}
int Polyline_abs(int *x, int *y, int count)
{
    if (count <= 0)
        return 0;
    Move_abs(x[count - 1], y[count - 1]);
    if (count < 2 || !coordinates.drawable)
        return 0;
    std::vector<Gpoint> points;
    points.reserve(count);
    for (int i = 0; i < count; ++i)
        points.push_back(coordinates.world(x[i], y[i]));
    return gpolyline(count, points.data());
}

int Polyline_rel(int *x, int *y, int count)
{
    for (int i = 0; i < count; ++i)
    {
        Move_rel(x[i], y[i]);
        x[i] = cur_x;
        y[i] = cur_y;
    }
    return Polyline_abs(x, y, count);
}

int Raster_int(int count, int height, int *values, int with_zeros, int color_type)
{
    return draw_raster_row(count, height,
        [values, with_zeros](int column) { return with_zeros || values[column] != 0; },
        [values, color_type](int column) {
            return color_type ? _get_color_index(values[column]) : values[column];
        });
}

int Set_RGB_color(unsigned char red[256], unsigned char green[256], unsigned char blue[256])
{
    for (int index = 0; index < 256; ++index)
        rgb_ramp[index] = {red[index], green[index], blue[index]};
    return 0;
}

int RGB_raster(int count, int height, unsigned char *red, unsigned char *green,
               unsigned char *blue, unsigned char *nulls)
{
    return draw_raster_row(count, height,
        [nulls](int column) { return !nulls || !nulls[column]; },
        [red, green, blue](int column) {
            return device_color({rgb_ramp[red[column]][0],
                                 rgb_ramp[green[column]][1],
                                 rgb_ramp[blue[column]][2]});
        });
}

namespace
{
enum class LocatorEcho : Gint { pointer = 1, line = 4, box = 5 };

int request_location(LocatorEcho echo, int anchor_x, int anchor_y,
                     int *x, int *y, int *button)
{
    *button = 3;
    if (workstation_type == GWSTYPE_PNG)
        return 0;

    Respond();
    Gloc initial = {};
    Gdefloc setup = {};
    if (ginqlocst(workstation, 1, &initial, &setup) != GERROR_NONE)
        return 0;
    initial = {screen_transform, coordinates.world(static_cast<Gfloat>(anchor_x),
                                                  static_cast<Gfloat>(anchor_y))};
    setup.promptEchoType = static_cast<Gint>(echo);
    setup.rectangleEcho = GLOC_ECHO_LINE;
    setup.lineEcho = {GECHO_SPECIFIED, {GLN_SOLID, 1, device_color(standard_rgb[WHITE])},
                      1, GINDIVIDUAL, GINDIVIDUAL, GINDIVIDUAL};
    if (ginitloc(workstation, 1, &initial, &setup) != GERROR_NONE ||
        gsetlocmode(workstation, 1, GREQUEST, GECHO) != GERROR_NONE)
        return 0;

    Gqloc location = {};
    Gpointerbutton trigger = GPOINTER_NONE;
    const Gint result = greqlocbutton(workstation, 1, &location, &trigger);
#if defined(GKS_X11) && defined(USE_G_SOCKS)
    if (workstation_type == GWSTYPE_X11)
    {
        Do_work(1);
        Gx11handles current = {};
        if (!monitor_shutdown_requested() && (!inquire_x11(current) || !current.window))
        {
            x11 = {};
            monitor_request_shutdown();
        }
    }
#endif
    if (result != GERROR_NONE || location.status != GOK)
        return 0;

    const Gpoint pixel = coordinates.screen(location.loc);
    *x = std::clamp(static_cast<int>(std::lround(pixel.x)), screen_left, screen_right - 1);
    *y = std::clamp(static_cast<int>(std::lround(pixel.y)), screen_top, screen_bottom - 1);
    switch (trigger)
    {
    case GPOINTER_NONE: // A keyboard trigger selects a point.
    case GPOINTER_PRIMARY: *button = 1; break;
    case GPOINTER_MIDDLE: *button = 2; break;
    case GPOINTER_SECONDARY: *button = 3; break;
    }
    return 0;
}
}

int Get_location_with_box(int cx, int cy, int *x, int *y, int *button)
{
    return request_location(LocatorEcho::box, cx, cy, x, y, button);
}

int Get_location_with_line(int cx, int cy, int *x, int *y, int *button)
{
    return request_location(LocatorEcho::line, cx, cy, x, y, button);
}

int Get_location_with_pointer(int *x, int *y, int *button)
{
    return request_location(LocatorEcho::pointer, *x, *y, x, y, button);
}

namespace
{
struct Panel
{
    Grect bounds;
    Gidim dimensions;
    std::vector<Gint> pixels;
};

std::unordered_map<std::string, Panel> panels;

Gipoint native_raster_size()
{
#if defined(GKS_WIN32) && defined(USE_MONITOR_NAMED_PIPES)
    RECT bounds = {};
    if (native_window && !IsIconic(native_window) && GetClientRect(native_window, &bounds))
        return {static_cast<int>(bounds.right), static_cast<int>(bounds.bottom)};
#endif
#if defined(GKS_X11) && defined(USE_G_SOCKS)
    XWindowAttributes attributes = {};
    if (x11.window && XGetWindowAttributes(x11.display, x11.window, &attributes))
        return {attributes.width, attributes.height};
#endif
    return {};
}
}

int Panel_save(char *name, int top, int bottom, int left, int right)
{
    if (workstation_type == GWSTYPE_PNG)
        return -1;

    top = std::max(top, screen_top);
    bottom = std::min(bottom, screen_bottom);
    left = std::max(left, screen_left);
    right = std::min(right, screen_right);
    if (top >= bottom || left >= right || !*name)
        return -1;

    Respond();
    if (monitor_shutdown_requested())
        return -1;
    const Gipoint size = native_raster_size();
    if (size.x < 2 || size.y < 2)
        return -1;

    Gwsti transform = {};
    if (ginqwstran(workstation, &transform) != GERROR_NONE)
        return -1;

    // Apply the display scale to GKS's current workstation viewport.
    const Gtran &view = transform.current;
    const double display_scale = std::min(
        (size.x - 1.0) / (screen_right - screen_left),
        (size.y - 1.0) / (screen_bottom - screen_top));
    const Gfloat scale = std::min(
        static_cast<Gfloat>(view.v.xmax * display_scale) / view.w.xmax,
        static_cast<Gfloat>(view.v.ymax * display_scale) / view.w.ymax);
    const Gpoint upper = coordinates.normalized(left - 0.5f, top - 0.5f);
    const Gpoint lower = coordinates.normalized(right - 0.5f, bottom - 0.5f);

    // Match the GKS cell array's half-open pixel bounds.
    const int x0 = std::max(0, static_cast<int>(std::ceil(upper.x * scale)));
    const int x1 = std::min(size.x, static_cast<int>(std::ceil(lower.x * scale)));
    const int y0 = std::max(0, static_cast<int>(std::ceil(size.y - 1.0 - upper.y * scale)));
    const int y1 = std::min(size.y, static_cast<int>(std::ceil(size.y - 1.0 - lower.y * scale)));
    if (x0 >= x1 || y0 >= y1)
        return -1;

    const Gpixelread request = {{x0, size.y - 1 - y0}, {x1 - x0, y1 - y0}, GPIXEL_RGB};
    const long long count = static_cast<long long>(request.dimensions.x) * request.dimensions.y;
    if (count > std::numeric_limits<Gint>::max() / static_cast<Gint>(sizeof(Gint)))
        return -1;

    try
    {
        Panel panel = {
            {{(x0 - 0.25f) / scale, (size.y - y0 - 0.75f) / scale},
             {(x1 - 0.25f) / scale, (size.y - y1 - 0.75f) / scale}},
            {static_cast<Guint>(request.dimensions.x), static_cast<Guint>(request.dimensions.y)},
            std::vector<Gint>(static_cast<std::size_t>(count))
        };
        Gescin in = {};
        in.workstation = {workstation, &request, sizeof request};
        Gescout out = {};
        out.extension = panel.pixels.data();
        Gint used = 0;
        if (gescape(GESC_DISPLAY_READ_PIXELS, &in, static_cast<Gint>(count * sizeof(Gint)),
                    &out, &used) != GERROR_NONE)
            return -1;

        for (Gint &pixel : panel.pixels)
            pixel = device_color({(pixel >> 16) & 255, (pixel >> 8) & 255, pixel & 255});
        panels.insert_or_assign(name, std::move(panel));
        return 0;
    }
    catch (const std::bad_alloc &)
    {
        return -1;
    }
}

int Panel_restore(char *name)
{
    const std::unordered_map<std::string, Panel>::iterator found = panels.find(name);
    if (found == panels.end())
        return -1;

    Panel &panel = found->second;
    // Panel rectangles are relative to the monitor rather than the active frame.
    if (gselntran(0) != GERROR_NONE)
        return -1;
    const Gint result = gcellarray(&panel.bounds, &panel.dimensions, panel.pixels.data());
    const Gint selected = gselntran(screen_transform);
    return (result || selected) ? -1 : 0;
}

int Panel_delete(char *name)
{
    return panels.erase(name) == 1 ? 0 : -1;
}
