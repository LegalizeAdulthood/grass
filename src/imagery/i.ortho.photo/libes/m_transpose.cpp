#include "mat.h"
#include "matrixdefs.h"
#include "local_proto.h"

/*
 * transpose: returns arg2 as the transpose of arg1
 */

int
transpose (MATRIX *a, MATRIX *b)
{
    int i, j, nr, nc;
    MATRIX m{};

    if (!matrix_defined(a))
        return ortho_matrix_diagnostic("\': arg1 not defined\n");

    nr = a->nrows;
    nc = a->ncols;

    for (i = 0; i < nr; i++)
        for (j = 0; j < nc; j++)
            m.x[j][i] = a->x[i][j];

    m.nrows = nc;
    m.ncols = nr;
    m_copy (b, &m);
    return 1;
}
