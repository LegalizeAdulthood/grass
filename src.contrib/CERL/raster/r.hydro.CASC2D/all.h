#pragma once

/*
 * Our "standard" includes
 */

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <gis.h>
#include <string.h>

/*
 * Our "standard" defines
 */

#define sign(a) ((a)<0.0? -1.0:1.0)
#define abs(x)  ((x)<0.0? -(x):(x))
#define TRUE 1
#define FALSE 0

/*
 * "Global" shared variable declarations.
 */

/*!!!!!!!!!!!!!!!!!!!!!!!!!
@@
@@ GLOBAL Common Variables
@@
@@!!!!!!!!!!!!!!!!!!!!!!!*/

extern int   nrows,ncols;
extern int   GNUM,TNUM;
extern double w;

/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
@@
@@ GLOBAL Channel Routing Variables
@@
@@!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/

extern int   *con_vect, *con_link, *con_node;
extern int   nlinks,maxnodes;
extern int   NODES,LINKS,NUM,NUMBPTS,NUMTBL,TBNUM;
extern float *qlat;

extern char  *channel_file,*chn_link_map,*chn_node_map;
extern int   chn_link_fd,chn_node_fd;
extern CELL  *chn_link_tmp,*chn_node_tmp;

/*!!!!!!!!!!!!!!!!!!!!!!!
@@
@@ GLOBAL Lake Variables
@@
@@!!!!!!!!!!!!!!!!!!!!!!*/

extern int   *lake_cat,*lake_cells;
extern double *lake_el, *qtolake;


/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  List of Functions
    Prototypes added 6-25-1999 by WB Hughes
!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/

void OV_FLOW(double dt, double rman, int row, int col, int vect, int vect2,
             double dmin, int vectout, int yes_dist_rough, int yes_flow_out,
             int set_flow_out_basin, float *elev, float *rough, float *h,
             float *dqov, int **space, double *vout_region);

void OV_LAKE(double rman, int vect, int vect2, double dmin,
             int yes_dist_rough, float *elev, float *rough, float *h,
             float *dqov);

void INF_NODIST(int itime, int vect, double dt, float *vinf, float *frate,
                int yes_w_inf_rate, float *K, float *H, float *P, float *M,
                double *hov);

void INF_REDIST(int yes_redist_vary, int vect, double dt, float *vinf,
                int itime, int *iter_pond_1, int *iter_i_less_k,
                float *teta_n, float *vinf_n, int yes_w_surf_moist,
                float *surf_moist, int yes_w_inf_rate, float *frate,
                int *no_wat_prof, int *iter_n, float *K, float *H, float *P,
                float *M, float *LN, float *RS, double *hov);

void INTERCEPTION(int vect, double dt, float *Inter, float *sv, float *exp,
                  double rainrate, float *intrate);

void RAIN_SQ_DIS(int yes_rg_mmhr, int **space, int nrg, int *grow, int *gcol,
                 double *rgint, float *rint);

void RAIN_THIESSEN(int yes_rg_mmhr, int **space, int nrg, int *grow,
                   int *gcol, double *rgint, float *rint);

void READ_GAGE_FILE(double *rgint, int nrg, FILE *rain_fd);

void WRITE_FILES(char buf[256], int windex, int itime, double dt, int num_w,
                 int yes_w_surf_dep, int *depth_fd, char *depth_file[2000],
                 int yes_w_inf_dep, int *inf_fd, char *inf_dep_file[2000],
                 int yes_w_surf_moist, int *surf_moist_fd,
                 char *surf_moist_file[2000], int yes_w_inf_rate,
                 int *inf_rate_fd, char *inf_rate_file[2000],
                 int yes_w_dis_rain, int rindex, int *dis_rain_fd,
                 char *dis_rain_file[2000], float *h, int yes_channel,
                 int yes_priess, int *ltype, int *nx1, int *chn_row,
                 int *chn_col, float *hch, float *yp, float *bel,
                 CELL *depth_tmp, CELL *inf_tmp, CELL *surf_moist_tmp,
                 CELL *inf_rate_tmp, CELL *dis_rain_tmp, int nitrn,
                 float *vinf, float *surf_moist, float *frate, float *rint,
                 int **space, int yes_lake, float *elev,
                 struct Colors *colors);

double CH_DEPTH(int link, int node, FILE *discharge_fd, double dt, double z,
                double depth, double wid, double qtoch, float *hch,
                double *dhch);

void CH_FLOW(int link, int node, int itmp, int vect, int vect2, int *ltype,
             double elev1, double elev2, int yes_chn_unif, float *bottom,
             float *chn_dep, float *sslope, float *strick, float *hch,
             float *dqch, double dt);

void CRASH(FILE *discharge_fd, int coindex, int vect, int link, int node,
           int itime, int **space, double dt, struct Cell_head window,
           float *Inter, float *h, float *vinf, int yes_intercep,
           int yes_inf, double *vintercep, double *vsur2, int yes_lake,
           double *vlake2, float *elev, double *vinftot);

void coeff(float *area, float *areap, float *yp, float *y, float *qp,
           float *q, float *width, double alpha, double beta, float *rk,
           float *rkp, int i, int j, float *a, float *b, float *c, float *d,
           float *g, float *rpk, float *ap, float *bp, float *cp, float *dp,
           float *gp, double grav, double theta, double delt, double delx,
           int yes_drain);

void ddsqoy(float *bottom, float *sslope, float *sslope2, float *strick,
            double delx, float *yp, float *bel, int *nx1, float *dqdy,
            int *ltype, float *chn_dep, float *mk0, float *pk0, float *mk1,
            float *pk1, float *xk, int *numhts, float *ht_spc,
            int *table_num, int NUMBPTS);

void dsqoy(float *bottom, float *sslope, float *sslope2, float *strick,
           double delx, float *yp, float *bel, int *nx1, float *dsdisch,
           int *ltype, float *chn_dep, float *mk0, float *pk0, float *mk1,
           float *pk1, float *xk, int *numhts, float *ht_spc, int *table_num,
           int NUMBPTS);

void dsyot(double t, double *ynew, int dltype, double lowspot,
           double highspot, double tdrain, double normout);

void flow_route(int iter, int itime, double delt, double delx, double alpha,
                double beta, double theta, double grav, int *depend,
                int *backdep, int *nx1, float *bel, float *yp, float *qp,
                float *strick, float *bottom, float *chn_dep, float *sslope,
                float *sslope2, int *ltype, int *ndep, double yfirst,
                double ystep, double qmin, float *marea0, float *parea0,
                float *mtw0, float *ptw0, float *mk0, float *pk0,
                float *marea1, float *parea1, float *mtw1, float *ptw1,
                float *mk1, float *pk1, int *numqpipe, int yes_drain,
                float *xarea, float *xtw, float *xk, int *numhts,
                float *ht_spc, int maxtab, int *table_num, int NUMBPTS,
                double lowspot, double highspot, double normout,
                double tdrain);

void norm_calc(int nl, int *nx1, int *ltype, int *backdep, float *yp,
               float *qp, float *bel, float *xarea, float *xtw, float *xk,
               int *numhts, float *ht_spc, int *table_num, double delx,
               int NUMBPTS, float *normout, float *sslope, float *bottom,
               float *strick, int yes_bkwater, double grav);

int trap_section(int i, int j, double d_bottom, double d_sslope,
                 double d_strick, double y, double d_bel, double *d_area,
                 double *d_konv, double *d_dkdy, double *d_width);

int brk_pnt_section(int i, int j, float *bel, float *yp, double y,
                    int *table_num, float *ht_spc, int *numhts, int NUMBPTS,
                    float *xarea, float *xtw, float *xk, double *ads,
                    double *kds, double *d_dkdy, double *d_width);

void read_input(FILE *iunit, FILE *yunit, FILE *qunit, float *grav,
                float *alpha, float *beta, float *theta, float *delx,
                float *delt, float *tt, int *nlinks, int *LINKS, int *NODES,
                int *NUM, int **depend, int **backdep, int **nx1,
                float **strick, float **bottom, float **sslope,
                float **sslope2, float **bel, float **qp, float **yp,
                int **ltype, int **ndep, int *maxnodes, float **chn_dep,
                float **marea0, float **parea0, float **mtw0, float **ptw0,
                float **mk0, float **pk0, float **marea1, float **parea1,
                float **mtw1, float **ptw1, float **mk1, float **pk1,
                int **numqpipe, int yes_drain, int yes_bkwater,
                int *yes_table, int **table_num, float *highspot,
                float *lowspot, float *qmin);

void read_table(FILE *tunit, int *NUMTBL, int *NUMBPTS, int *TBNUM,
                float **xarea, float **xtw, float **xk, int **numhts,
                float **ht_spc, int *maxtab);

void reservoir(int j, int ninfs, int *depend, int *backdep, float *qp,
               double delt, int *nx1, double qmin, float spilel);

void section(float *bottom, float *sslope, float *sslope2, float *strick,
             float *yp, float *bel, float *areap, float *rkp, float *rpk,
             float *width, int *nx1, int *ltype, float *chn_dep,
             float *marea0, float *parea0, float *mtw0, float *ptw0,
             float *mk0, float *pk0, float *marea1, float *parea1,
             float *mtw1, float *ptw1, float *mk1, float *pk1, float *xarea,
             float *xtw, float *xk, int *numhts, float *ht_spc, int maxtab,
             int *table_num, int NUMBPTS);

void spill(double t, float *qus, int j, double spilwidth, double spilcoef,
           double spilelev, double qmin, int *depend, int lakenum,
           int *numqpipe, float *strick, float *bottom, int yes_drain);

void usqot(double t, float *qus, int j, double qmin, int yes_drain);

void weir_coeff(int i, int j, float *alpha, float *ww, float *beta,
                float *bel, float *y, float *q, float *a, float *b, float *c,
                float *d, float *g, float *ap, float *bp, float *cp,
                float *dp, float *gp, double grav);
