#include <stdio.h>

#include "driver.h"
#include "driverlib.h"

#define FILE_NAME "D_cell"

extern unsigned char Cur_color;
extern char *Filename;
extern FILE *Temp_fp;
extern unsigned char Color_table[256][3];
extern unsigned char *Row_buf;

/* bresline.cpp */
int bres_line(int x1, int y1, int x2, int y2);
/* file_io.cpp */
int put_row(int y, int x1, int x2, const unsigned char *data);
int get_row(int y, int x1, int x2, unsigned char *data);
int store_xy(int x, int y);
int horiz_line(int y, int x1, int x2);
/* polyfill.cpp */
int polyfill(int *x, int *y, int count, int (*fill)(int y, int x1, int x2));
