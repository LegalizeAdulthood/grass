/*
 * modified by Brown in June 1999 - added elatt & smatt
 * modified by Mitasova Nov. 9, 1999 - added parameter for dtens to output2d
*/
#include "Vect.h"
#include "bitmap.h"
#include "dataquad.h"
#include "tree.h"
#include "points.h"


struct interp_params;
typedef int (*IL_grid_calc_fn)(struct interp_params *params,
    struct quaddata *data, struct BM *bitmask, double zmin, double zmax,
    double *zminac, double *zmaxac, double *gmin, double *gmax,
    double *c1min, double *c1max, double *c2min, double *c2max,
    double *ertot, double *b, int offset1, double dnorm);
typedef int (*IL_matrix_create_fn)(struct interp_params *params,
    struct triple *points, int n_points, double **matrix, int *indx);
typedef int (*IL_check_points_fn)(struct interp_params *params,
    struct quaddata *data, double *b, double *ertot, double zmin,
    double dnorm);
typedef int (*IL_secpar_fn)(struct interp_params *params, int ngstc,
    int nszc, int k, struct BM *bitmask, double *gmin, double *gmax,
    double *c1min, double *c1max, double *c2min, double *c2max, int cond1,
    int cond2);
typedef double (*IL_interp_fn)(double r, double fi);
typedef int (*IL_interpder_fn)(double r, double fi, double *gd1,
    double *gd2);
typedef int (*IL_wr_temp_fn)(struct interp_params *params, int ngstc,
    int nszc, int offset2);

struct interp_params
{
   double zmult;       /* multiplier for z-values */
   FILE *fdinp;         /* input stream */
   int elatt;       /* which floating point attr to use? first = 1, second = 2, etc */
   int smatt;       /* which floating point attr to use for smoothing? first = 1, second = 2, etc */
   int kmin;           /* min number of points per segment for interpolation */
   int kmax;           /* max number of points per segment */
   char *maskmap;       /* name of mask */
   int nsizr,nsizc;     /* number of rows and columns */
   DCELL *az,*adx,*ady,*adxx,*adyy,*adxy;  /* array for interpolated values */
   double fi;                               /* tension */
   int    KMAX2;                            /* max num. of points for interp.*/
   int    scik1,scik2,scik3;                /* multipliers for interp. values*/
   double        rsm;               /* smoothing */
   char   *elev,*slope,*aspect,*pcurv,*tcurv,*mcurv; /* output files */
   double dmin;                             /* min distance between points */
   double x_orig, y_orig;                   /* origin */
   int    deriv;                            /* 1 if compute partial derivs */
   double theta;			   /* anisotropy angle, 0=East,counter-clockwise */
   double scalex;			   /* anisotropy scaling factor */
   struct TimeStamp *ts;                      /* timestamp for raster files */
   FILE   *Tmp_fd_z,*Tmp_fd_dx,*Tmp_fd_dy,  /* temp files for writing interp.*/
          *Tmp_fd_xx,*Tmp_fd_yy,*Tmp_fd_xy; /* values */
   FILE   *fddevi;     /* pointer to deviations file */

   IL_grid_calc_fn grid_calc;                  /*calculates grid for given segm*/
   IL_matrix_create_fn matrix_create;              /*creates matrix for a given segm*/
   IL_check_points_fn check_points;               /*checks interp. func. at points */
   IL_secpar_fn secpar;                     /* calculates aspect,slope,curv. */
   IL_interp_fn interp;                     /* radial  based interp. function*/
   IL_interpder_fn interpder;                  /* interp. func. for derivatives */
   IL_wr_temp_fn wr_temp;                    /* writes temp files */

};
/* distance.c */
double IL_dist_square(double *, double *, int);
/* func2d.c */
double IL_crst(double r, double fi);
int IL_crstg(double r, double fi, double *gd1, double *gd2);
/* init2d.c */
void IL_init_params_2d(struct interp_params *params, FILE *inp, int elatt,
    int smatt, double zm, int k1, int k2, char *msk, int rows, int cols,
    DCELL *ar1, DCELL *ar2, DCELL *ar3, DCELL *ar4, DCELL *ar5, DCELL *ar6,
    double tension, int k3, int sc1, int sc2, int sc3, double sm, char *f1,
    char *f2, char *f3, char *f4, char *f5, char *f6, double dm,
    double x_or, double y_or, int der, double tet, double scl, FILE *t1,
    FILE *t2, FILE *t3, FILE *t4, FILE *t5, FILE *t6, FILE *dev,
    struct TimeStamp *ts);

void IL_init_func_2d(struct interp_params *params, IL_grid_calc_fn grid_f,
    IL_matrix_create_fn matr_f, IL_check_points_fn point_f,
    IL_secpar_fn secp_f, IL_interp_fn interp_f, IL_interpder_fn interpder_f,
    IL_wr_temp_fn temp_f);
/* input2d.c */
int IL_input_data_2d(struct interp_params *params, struct tree_info *info,
    double *xmin, double *xmax, double *ymin, double *ymax, double *zmin,
    double *zmax, int *n_points);
struct BM * IL_create_bitmask(struct interp_params *params);
int translate_quad(struct multtree *tree, double numberx, double numbery,
    double numberz, int n_leafs);
/* interp2d.c */
int IL_grid_calc_2d(struct interp_params *params, struct quaddata *data,
    struct BM *bitmask, double zmin, double zmax, double *zminac,
    double *zmaxac, double *gmin, double *gmax, double *c1min,
    double *c1max, double *c2min, double *c2max, double *ertot, double *b,
    int offset1, double dnorm);
/* matrix.c */
int IL_matrix_create(struct interp_params *params, struct triple *points,
    int n_points, double **matrix, int *indx);
/* minmax.c */
int min1(int arg1, int arg2);
int max1(int arg1, int arg2);
double amax1(double arg1, double arg2);
double amin1(double arg1, double arg2);
/* newsegm2d.c */
int IL_interp_segments_new_2d(struct interp_params *, struct tree_info *, struct multtree *, struct BM *, double, double, double *, double *, double *, double *, double *, double *, double *, double *, double *, int, int, double);
/* output2d.c */
int IL_output_2d(struct interp_params *params, struct Cell_head *cellhd,
    double zmin, double zmax, double zminac, double zmaxac, double c1min,
    double c1max, double c2min, double c2max, double gmin, double gmax,
    double ertot, char *input, double dnorm, int dtens, int vect,
    int n_points);
/* point2d.c */
int IL_check_at_points_2d(struct interp_params *params,
    struct quaddata *data, double *b, double *ertot, double zmin,
    double dnorm);
/* resout2d.c */
/* resout2dmod.c */
int IL_resample_output_2d(struct interp_params *params, double zmin,
    double zmax, double zminac, double zmaxac, double c1min, double c1max,
    double c2min, double c2max, double gmin, double gmax, double ertot,
    char *input, double *dnorm, struct Cell_head *outhd,
    struct Cell_head *winhd, char *smooth, int n_points);
/* ressegm2d.c */
int IL_resample_interp_segments_2d(struct interp_params *params,
    struct BM *bitmask, double zmin, double zmax, double *zminac,
    double *zmaxac, double *gmin, double *gmax, double *c1min,
    double *c1max, double *c2min, double *c2max, double *ertot, int offset1,
    double *dnorm, int iselev, int overlap, int inp_rows, int inp_cols,
    int fdsmooth, int fdinp, double ns_res, double ew_res,
    double inp_ns_res, double inp_ew_res, int dtens);
/* secpar2d.c */
int IL_secpar_loop_2d(struct interp_params *params, int ngstc, int nszc,
    int k, struct BM *bitmask, double *gmin, double *gmax, double *c1min,
    double *c1max, double *c2min, double *c2max, int cond1, int cond2);
/* segmen2d.c */
int IL_interp_segments_2d(struct interp_params *params,
    struct tree_info *info, struct multtree *tree, struct BM *bitmask,
    double zmin, double zmax, double *zminac, double *zmaxac, double *gmin,
    double *gmax, double *c1min, double *c1max, double *c2min,
    double *c2max, double *ertot, int totsegm, int offset1, double dnorm);
/* vinput2d.c */
int IL_vector_input_data_2d(struct interp_params *params,
    struct Map_info *Map, struct Categories *cats, int iselev,
    struct tree_info *info, double *xmin, double *xmax, double *ymin,
    double *ymax, double *zmin, double *zmax, int *n_points, double *dmax);
int process_point(double x, double y, double z, struct tree_info *info,
    double zmult, double *xmin, double *xmax, double *ymin, double *ymax,
    double *zmin, double *zmax, int *npoint, int *OUTRANGE, int iselev,
    int *total);
/* write2d.c */
int IL_write_temp_2d(struct interp_params *params, int ngstc, int nszc,
    int offset2);
