#include "driver.h"
#include "driverlib.h"

int Graph_Set(int argc, char *argv[])
{
    NCOLORS = 256;
    return 0;
}

int Graph_Close() { return 0; }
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
