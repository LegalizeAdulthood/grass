#pragma once

/*
*$Id$
************************************************************
* MODULE: r.le.patch/r.le.trace.h                          *
*         Version 5.0                Nov. 1, 2001          *
*				                           *
* AUTHOR: W.L. Baker, University of Wyoming                *
*         BAKERWL@UWYO.EDU                                 *
*                                                          *
* PURPOSE: To analyze attributes of patches in a landscape *
*         r.le.trace.h lists include files, defines the    *
*         data structures, and lists the modules for       *
*         r.le.trace                                       *
*				                           *
* COPYRIGHT: (C) 2001 by W.L. Baker                        *
*                                                          *
* This program is free software under the GNU General      *
* Public License(>=v2).  Read the file COPYING that comes  *
* with GRASS for details                                   *
*				                           *
************************************************************/

#include "config.h"
#include "stdio.h"
#include "math.h"
#include "ctype.h"
#include "stdlib.h"
#include "string.h"
#include "gis.h"
#include "display.h"
#include "raster.h"

#define EQ(a, b)    (a-b < 0.01 && a-b > -0.01 )
#define BIG   500000000.0
#define MIN   5
#define NULLPTR (PATCH *) 0

typedef struct pt {
	int	     row, col;
	struct pt    *next;
	} PT;

typedef struct patch {
	double        att;
        int           num, n, s, e, w, npts;
	double	      c_row, c_col;
	double        area, perim, long_axis;
        double	      edge, core;
	int	     *row;
	int	     *col;
	int           twist;
	float         omega;
	struct patch *next;
	} PATCH;

struct CHOICE {
	char fn[30], out[30];
	int patchmap, trace, perim2;
        int  all;
        int  boundary[5];
};

void set_map(char *name, struct Cell_head window, int top, int bot, int left, int right, char *fn);
void show_patch(char *fn, double *msc, char *name);
void patch_attr(FILE *fp, PATCH *p, int show);
void draw_patch(PATCH *p, double *m);
void scr_cell(struct Cell_head *wind, int top, int bot, int left, int right, double *m);
void cell_clip_drv(int col0, int row0, int ncols, int nrows, double **value, int index);
void cell_clip(DCELL **buf, DCELL **null_buf, int row0, int col0, int nrows, int ncols, int index, int *centernull);
int   is_not_empty_buffer(void);
int   center_is_not_zero(void);
void trace(int nrows, int ncols, DCELL **buf, DCELL **null_buf, CELL **pat);
PATCH *get_bd(int row0, int col0, int nrows, int ncols, double category_number, DCELL **buf, DCELL **null_buf, PATCH *p_list, CELL **pat);
int yes_nb(int *di, int *dj, DCELL **buf, double category_number, int i, int j, int nrows, int ncols);
void clockwise(int *i, int *j);

void user_input(int argc, char **argv);
