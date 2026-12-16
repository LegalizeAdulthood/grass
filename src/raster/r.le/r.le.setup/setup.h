#pragma once

/*
*$Id$
************************************************************
* MODULE: r.le.setup/setup.h                               *
*         Version 5.0beta            Oct. 1, 2001          *
*				                           *
* AUTHOR: W.L. Baker, University of Wyoming                *
*         BAKERWL@UWYO.EDU                                 *
*                                                          *
* PURPOSE: To set up sampling areas, which can can then    *
*         be used to obtain data using the r.le.dist,      *
*         r.le.patch, and r.le.pixel programs.  The        *
*         setup.h code contains structure definitions      *
*         and lists of modules in r.le.setup               *
*				                           *
* COPYRIGHT: (C) 2001 by W.L. Baker                        *
*                                                          *
* This program is free software under the GNU General      *
* Public License(>=v2).  Read the file COPYING that comes  *
* with GRASS for details                                   *
*				                           *
************************************************************/

#include "stdio.h"
#include "math.h"
#include "signal.h"
#include "setjmp.h"
#include "ctype.h"
#include "stdlib.h"
#include "string.h"
#include "gis.h"
#include "display.h"
#include "raster.h"
#include "sys/types.h"


/* #include "dig_defines.h" */
/* #include "dig_structs.h" */
/* #include "dig_head.h" */



#define  SML   0.5
#define EQ(a, b)    (a-b < 0.01 && a-b > -0.01 )
#define BIG   1000000000.0

#ifdef MAIN
jmp_buf jmp;
#else
extern jmp_buf jmp;
#endif


/** main.cpp **/

void  get_pwd(void);

/** sample.cpp **/
void sample(int t0, int b0, int l0, int r0, char *name, char *name1, char *name2, double *msc);
void man_unit(int t, int b, int l, int r, char *n1, char *n2, char *n3, double *mx, int fmask);
void draw_grid(int l, int t, int w_w, int w_l, int h_d, int v_d, int starty, int startx, double colratio, double rowratio);
int calc_unit_loc(double radius, int top, int bot, int left, int right, double ratio, int u_w, int u_l, int method, double intv, int num, int h_d, int v_d, int *ux, int *uy, int *sites, int startx, int starty, int fmask, int nx, double x, double y);
void get_rd(int exp1, int exp2, int dx, int dy, int u_w, int u_l, int *l, int *t);
void f(int signal_number);
int overlap(int x1, int y1, int x2, int y2, int dx, int dy);
int calc_num(int w_w, int w_l, double ratio, int u_w, int u_l, int method, double intv, int startx, int starty, int size, int count);
void graph_unit(int t, int b, int l, int r, char *n1, char *n2, char *n3, double *mx, int fmask);
void draw_box(int x0, int y0, int xp, int yp, int thick);
void draw_circle(int x0, int y0, int xp, int yp, int thick);
void numtrap(int n, double *a);


/** mv_wind.cpp **/
void mov_wind(int t, int b, int l, int r, char *n1, char *n2, char *n3, double *mx);


/** ask_group.cpp **/
int ask_group(char **sel);
int get_group_drv(char **sel);
void ask_limits(char *name, char *str);
void  ask_move_recl(void);
void get_index(FILE *fp);
void  ask_reclass(void);
void get_1recl(char *buf, int singles);
void  ask_fromto(void);
int   search_fn(void);
FILE  *fopen0(const char *name, const char *flag);


/** setup.cpp **/
void set_map(char *name, char *name1, char *name2, struct Cell_head window, int top, int bot, int left, int right);
void change_color(char *name, char *name1, char *name2);
void set_frame(double *msc, int *t, int *b, int *l, int *r);
void set_rgn(double *msc, char *name, char *name1, char *name2);
void  def_rgn(void);
void ppoint(double *m, int x, int y, int num);
void pbutton(int opt);
void save_rgn(char *name, char *tempfile, FILE *tmp, int *x, int *y, int pts, int category_number, int opt);
void print_hd(FILE *mapfile, struct Cell_head *universe);
void scr_cell(struct Cell_head *wind, int top, int bot, int left, int right, double *m);
void paint_map(char *n1, char *n2, char *n3);



void user_input(int argc, char **argv);
