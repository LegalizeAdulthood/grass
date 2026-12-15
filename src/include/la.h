/******************************************************************************
 * la.h
 * wrapper modules for linear algebra problems
 * Structures, definitions and prototypes.
 * linking to BLAS / LAPACK (and others?)

 * @Copyright David D.Gray <ddgray@armadce.demon.co.uk>
 * 26th. Sep. 2000
 * Last updated 28th. Sep. 2000
 *

 * This file is part of GRASS GIS. It is free software. You can 
 * redistribute it and/or modify it under the terms of 
 * the GNU General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option)
 * any later version.
 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 ******************************************************************************/

#ifndef LA_H_
#define LA_H_

#include <stdio.h>

/* Useful defines */

#define MAX_POS          1   /* Indicates maximum value         */
#define MAX_NEG         -1   /* Indicates minimum value         */
#define MAX_ABS          0   /* Indicates absolute value        */

#define DO_COMPACT       0   /* Elliminate unnecessary rows (cols) in matrix  */
#define NO_COMPACT       1   /* ... or not                                    */


/* Operations should know type of coefficient matrix, so that
   they can call the right driver
*/

typedef enum { NONSYM, SYM, HERMITIAN } mat_type;
typedef enum { MATRIX_, ROWVEC_, COLVEC_ } mat_spec;
typedef enum { RVEC, CVEC }             vtype;



/************************************************************
 *                                                          *
 * A general matrix wrapper for use with BLAS / LAPACK      *
 *  routines, and perhaps elsewhere                         *
 *                                                          *
 ************************************************************/

typedef struct matrix_ {

  mat_spec type;      /* Is it doing duty as a matrix, row vector or
			 column vector?
		      */

  int v_indx;         /* In the event this is serving as a vector, which
			 row(column) is active?  If a matrix this is ignored.
			 If the value is <0, the first row(column) is
			 assumed, ie. index 0.
		      */

  int rows, cols;    /* Rows and columns of matrix */
  int ldim;          /* Lead dimension of matrix.
			How many `rows' are alloc'ed? May exceed
			the real number of rows `rows'
		     */
  double *vals;  /* The values (should be dimensioned to
			lda * cols
		     */
  int is_init;       /* Is this matrix initialised: values array
			is allocated and parameters set ?
		     */
}  mat_struct;

typedef mat_struct vec_struct;



/* Prototypes */

#ifdef __cplusplus
extern "C" {
#endif

/* Matrix routines corresponding to BLAS Level III */

mat_struct *G_matrix_init(int rows, int columns, int stride);
int G_matrix_set(mat_struct *matrix, int rows, int columns, int stride);
mat_struct *G_matrix_copy(const mat_struct *matrix);
mat_struct *G_matrix_add(mat_struct *left, mat_struct *right);
mat_struct *G_matrix_subtract(mat_struct *left, mat_struct *right);
mat_struct *G_matrix_scale(mat_struct *matrix, double factor);
mat_struct *G_matrix_product(mat_struct *left, mat_struct *right);
mat_struct *G_matrix_transpose(mat_struct *matrix);
int G_matrix_LU_solve(const mat_struct *matrix, mat_struct **solution,
                      const mat_struct *rhs, mat_type type);
mat_struct *G_matrix_inverse(mat_struct *matrix);
void G_matrix_free(mat_struct *matrix);
void G_matrix_print(mat_struct *matrix);
int G_matrix_set_element(mat_struct *matrix, int row, int column, double value);
double G_matrix_get_element(mat_struct *matrix, int row, int column);

/* Matrix-vector routines corresponding to BLAS Level II */

vec_struct *G_matvect_get_column(mat_struct *matrix, int column);
vec_struct *G_matvect_get_row(mat_struct *matrix, int row);
int G_matvect_extract_vector(mat_struct *matrix, vtype type, int index);
int G_matvect_retrieve_matrix(vec_struct *vector);

/* Vector routines corresponding to BLAS Level I */

vec_struct *G_vector_init(int count, int stride, vtype type);
int G_vector_set(vec_struct *vector, int count, int stride, vtype type, int index);
double G_vector_norm_euclid(vec_struct *vector);
double G_vector_norm_maxval(vec_struct *vector, int mode);
vec_struct *G_vector_copy(const vec_struct *vector, int compact);

/* Matrix and vector routines corresponding to ?? */

void G_vector_free(vec_struct *vector);
vec_struct *G_vector_sub(vec_struct *left, vec_struct *right, vec_struct *out);
double G_vector_norm1(vec_struct *vector);
int G_matrix_read(FILE *input, mat_struct *matrix);
int G_matrix_stdin(mat_struct *matrix);
int G_matrix_eigen_sort(vec_struct *values, mat_struct *vectors);

#ifdef __cplusplus
}
#endif

#endif /* LA_H_ */
