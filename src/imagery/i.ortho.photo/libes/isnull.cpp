#include <math.h>
#include "mat.h"
#include "matrixdefs.h"
#include "local_proto.h"

#define ZERO 1.0e-8

/*
 * isnull: returns 1 if matrix is null, else 0.
 */

int isnull (MATRIX *a)
{
    int i, j, rows, cols;

    if (!matrix_defined(a))
        return ortho_matrix_diagnostic("isnull: argument not defined.\n");

    rows = a->nrows;
    cols = a->ncols;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            if ((fabs (a->x[i][j]) - ZERO) > ZERO)
                return 0;

    return 1;
}
