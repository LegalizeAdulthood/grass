#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <thread>
#include <windows.h>
#include "driver.h"
#include "driverlib.h"

namespace
{
std::atomic<bool> closing{false};
std::thread event_source;
}

int Graph_Set(int argc, char *argv[])
{
    NCOLORS = 256;
    if (const char *event_file = std::getenv("GRASS_MONITOR_EVENT_FILE"))
    {
        MSG message;
        PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
        const DWORD monitor_thread = GetCurrentThreadId();
        const std::filesystem::path signal(event_file);
        event_source = std::thread([monitor_thread, signal] {
            while (!closing && !std::filesystem::exists(signal))
                Sleep(5);
            if (!closing)
                PostThreadMessageW(monitor_thread, WM_QUIT, 0, 0);
        });
    }
    return 0;
}

int Graph_Close()
{
    closing = true;
    if (event_source.joinable())
        event_source.join();
    return 0;
}
int can_do_float() { return 1; }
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
