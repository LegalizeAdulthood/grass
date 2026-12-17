#include "mat.h"
#include "matrixdefs.h"
#include "local_proto.h"

/*
 * zero: returns arg2 zero filled
 */

int zero (MATRIX *a)
{
    int i, j;

    if (!matrix_defined(a))
        return ortho_matrix_diagnostic("zero: matrix is not defined\n");

    for (i = 0 ; i < a->nrows ; i++)
      for (j = 0; j < a->ncols; j++)
          a->x[i][j] = 0.0;

    return 1;
}
