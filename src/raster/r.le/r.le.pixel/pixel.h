#pragma once

/*
*$Id$
************************************************************
* MODULE: r.le.pixel/pixel.h                               *
*         Version 5.0                Nov. 1, 2001          *
*				                           *
* AUTHOR: W.L. Baker, University of Wyoming                *
*         BAKERWL@UWYO.EDU                                 *
*                                                          *
* PURPOSE: To analyze pixel-scale landscape properties     *
*         pixel.h lists include files, defines data        *
*         structures, and lists modules                    *
*				                           *
* COPYRIGHT: (C) 2001 by W.L. Baker                        *
*                                                          *
* This program is free software under the GNU General      *
* Public License(>=v2).  Read the file COPYING that comes  *
* with GRASS for details                                   *
*				                           *
************************************************************/

#include "config.h"
#include <stdio.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "gis.h"

#define  BIG   1000000000.0
#define  MAX   800


struct CHOICE {
	char fn[30], reg[30], wrum;
	int  edge, tex, fb, units, z, edgemap;
	int  att[5], div[5], te2[6];
	int  jux[3], edg[3];
};

typedef struct reglist {
        int             att;
        int             n, s, e, w;
        struct reglist  *next;
        } REGLIST;


/** main.c **/
void  parse_cmd();
void  parse_mv();
int   get_int();

/** driver.c **/
void  texture_fore();
void  mv_driver();
void set_colors(char *name);
void read_mwind(int *uw, int *ul, int *nc, int *nr, int *x0, int *y0, float *radius);
void meter2(int n, int i, int div);
void  unit_driver();
void run_clip(int ncols, int nrows, int u_w, int u_l, int left, int top, CELL **units, int id, int cntwhole, float radius);
void  whole_reg_driver();
FILE  *fopen0(const char *name, const char *flag);
FILE  *fopen1(const char *name, const char *flag);
FILE  *fopen2(const char *name, const char *flag);
FILE  *fopen3(const char *name, const char *flag);
void get_rich_whole(double att, double rich[], int *cnt);


/** cellclip.c **/
void cell_clip_drv(int col0, int row0, int ncols, int nrows, double **value, int index, int cntwhole, float radius);
void cell_clip(DCELL **buf, char **null_buf, int row0, int col0, int nrows, int ncols, int index, float radius);
void get_rich(double att, double rich[], int *cnt);
int is_not_empty_buffer(DCELL **buf, char **null_buf, int rows, int cols);
int center_is_not_null(DCELL **buf, char **null_buf, int rows, int cols);
int compar(const void *left, const void *right);


/** texture.c **/
void mv_texture(int nrows, int ncols, double **buf, char **null_buf, double **value, int index, double *rich, int cnt, int cntwhole);
void df_texture(int nrows, int ncols, double **buf, char **null_buf, double *rich, int cnt, int cntwhole);
void cal_att(double **buf, char **null_buf, int i0, int j0, int nr, int nc, double *attr);
void cal_divers(double **buf, char **null_buf, int i0, int j0, int nr, int nc, int lc, int cnt, double *diver);
void cal_tex(double **buf, char **null_buf, int i0, int j0, int nr, int nc, int lc, double *rich, int cnt, double *tex);
void cal_edge(double **buf, char **null_buf, int i0, int j0, int nr, int nc, int lc, double *edge, int cntwhole, double *atts, double **weight, double *edgeatts, double **edgemat, int *edge1, int *edge2);
void read_weight(int richcount, double atts[], double **weight);
void read_edge(int richcount, double atts[], double **edge);
int find_loc(int richcount, double atts[], double test);
int find_edge(int richcount, double atts[], double test);
int check_order(double att, double *rich);

/** input.c **/
void user_input(int argc, char **argv);

