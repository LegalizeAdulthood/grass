#ifndef GRASS_ORTHO_MATRIX_DEFS_H
#define GRASS_ORTHO_MATRIX_DEFS_H

/* Matrix operations for orthoref. */
#include "mat.h"

inline bool matrix_defined(const MATRIX *value)
{
    return value && value->nrows > 0 && value->nrows <= MAXROWS &&
           value->ncols > 0 && value->ncols <= MAXCOLS;
}

int m_add(MATRIX *left, MATRIX *right, MATRIX *result);
int m_copy(MATRIX *result, MATRIX *source);
int inverse(MATRIX *matrix, MATRIX *result);
int isnull(MATRIX *matrix);
int m_mult(MATRIX *left, MATRIX *right, MATRIX *result);
int transpose(MATRIX *matrix, MATRIX *result);
int zero(MATRIX *matrix);

#endif
