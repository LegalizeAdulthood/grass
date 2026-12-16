#ifndef GRASS_TRANSFORM_H
#define GRASS_TRANSFORM_H

/* This is the definition file for the libtrans functions.
    These are the tools that move data from one coordinate system into
    another.
*/
/* to give the size of the multi-dim array parameter is necessary here,
   because DEC's cc V5.6-079 on Digital UNIX V4.0 (Rev. 878) seems to need it
 */
#define DIM_matrix 3

#ifdef __cplusplus
extern "C" {
#endif

/* inverse.cpp */
int inverse(double matrix[DIM_matrix][DIM_matrix]);
int isnull(double matrix[DIM_matrix][DIM_matrix]);
/* m_mult.cpp */
int m_mult(double matrix[DIM_matrix][DIM_matrix], double *values, double *product);
/* transform.cpp */
int compute_transformation_coef(double *ax, double *ay, double *bx, double *by,
                                int *use, int count);
int transform_a_into_b(double ax, double ay, double *bx, double *by);
int transform_b_into_a(double bx, double by, double *ax, double *ay);
int residuals_a_predicts_b(double *ax, double *ay, double *bx, double *by,
                           int *use, int count, double *residuals, double *rms);
int residuals_b_predicts_a(double *ax, double *ay, double *bx, double *by,
                           int *use, int count, double *residuals, double *rms);

#ifdef __cplusplus
}
#endif

#endif
