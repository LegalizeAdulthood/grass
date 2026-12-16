#pragma once

/*
*$Id$
************************************************************
* MODULE: r.le.patch/patch.h                               *
*         Version 5.0                Nov. 1, 2001          *
*				                           *
* AUTHOR: W.L. Baker, University of Wyoming                *
*         BAKERWL@UWYO.EDU                                 *
*                                                          *
* PURPOSE: To analyze attributes of patches in a landscape *
*         patch.h lists include files, defines the data    *
*         structures, and lists the modules for r.le.patch *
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
#include <sys/types.h>
#include <time.h>
#include <setjmp.h>
#include <math.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "gis.h"

#define  SML   0.5
#define  MIN   2
#define  EQ(a, b)    (a-b < 0.01 && a-b > -0.01 )
#define  BIG   1000000000.0
#define  PI    3.14159

#ifdef MAIN
jmp_buf  jmp;
#else
extern jmp_buf  jmp;
#endif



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
	char fn[30], reg[30],out[30],
	     wrum;
	int  core2, size2, shape2,
	     edge, fb, coremap, units;
        int  perim2, trace, patchmap;
        int  Mx[4];
        int  att[9], size[9], shape[8],
	     boundary[5], perim[8], core[11];
        } ;

typedef struct reglist {
        int  		att;
        int  		n, s, e, w;
	struct reglist	*next;
        } REGLIST;


/** input.cpp **/
void user_input(int argc, char **argv);

/** driver.c **/
void  patch_fore();
void  open_files();
void read_line(char *name, int line, int n, int *value, float *fvalue, int *number_classes);
void  read_recl_tb();
void read_para(char *name, int line, float *value, int *count);
void  get_para();
void  free_para();

void  mv_driver();
void read_mwind(int *uw, int *ul, int *nc, int *nr, int *x0, int *y0, float *radius);
void set_colors(char *name);
void  get_para_mv();
int   need_gp();

void  whole_reg_driver();
void  unit_driver();
void run_clip(int ncols, int nrows, int u_w, int u_l, int left, int top, CELL **units, int id, float radius);

void meter(int n, int i, int div);
FILE  *fopen0(const char *name, const char *flag);
FILE  *fopen1(const char *name, const char *flag);
FILE  *fopen2(const char *name, const char *flag);


/** trace.c **/
void cell_clip_drv(int col0, int row0, int ncols, int nrows, double **value, int index, float radius);
void cell_clip(DCELL **buf, DCELL **null_buf, int row0, int col0, int nrows, int ncols, int index, float radius, int *centernull, int *empty);
int    is_not_empty_buffer();
int    center_is_not_null();
void trace(int nrows, int ncols, DCELL **buf, DCELL **null_buf, CELL **pat, DCELL **cor);
PATCH *get_bd(int row0, int col0, int nrows, int ncols, double category, DCELL **buf, DCELL **null_buf, PATCH *p_list, CELL **pat, DCELL **cor);
void clockwise(int *i, int *j);
void   counterclockwise();
int yes_nb(int *di, int *dj, DCELL **buf, double category, int i, int j, int nrows, int ncols);


/** patch.c **/
void df_patch(PATCH *patch_list);
void mv_patch(PATCH *patch_list, double **value, int index);

double  eu_dist();
double eu_d(double x1, double y1, double x2, double y2);
int in_group(double att, float *group, int r);
int     check_order();
int index_coh(double att, float *group);
int recl_coh(double att);

void m_att(PATCH *tmp, double **value, int index);
void m_core(PATCH *tmp, double **value, int index);
void m_size(PATCH *tmp, double **value, int index);
void m_shape(PATCH *tmp, int way, double **value, int index);
void m_perim(PATCH *tmp, double **value, int index);
void m_boundary(PATCH *tmp, double **value, int index);

void df_att(PATCH *tmp, int type_coh, int *type_dens);
void df_core(PATCH *tmp, int type_coh, int *type_dens);
void df_size(PATCH *tmp, int type_coh, int *type_dens);
void df_shape(PATCH *tmp, int type_coh, int *type_dens);
void df_perim(PATCH *tmp, int type_coh, int *type_dens);
void df_boundary(PATCH *tmp);

void save_att(double w_att, double w_att2, double t_size, double t_size2, double sum, double sum2, int *density, double *area);
void save_core(double sumc2, double sume2, double mcore, double medge, double *mcore1, double *medge1, double *sum22c, double *sum22e, int *densityc, int *densitye, int *type_dens, int **density1c, int **density1e);
void save_size(double sum2, double msize, double *msize1, double *sum22, int *density, int *type_dens, int **density1);
void save_shape(double sq1, double sq2, double sq3, double *sqr11, double *sqr21, double *sqr31, double mshape, double mshape_p, double mshape_r, double *mshape1, double *mshape1_p, double *mshape1_r, int *type_dens, int *den1, int *den2, int *den3, int **density1, int **density2, int **density3);
void    fit();


