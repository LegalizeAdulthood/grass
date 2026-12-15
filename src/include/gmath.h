/******************************************************************************
 * gmath.h
 * Top level header file for gmath units

 * @Copyright David D.Gray <ddgray@armadce.demon.co.uk>
 * 27th. Sep. 2000
 * Last updated: $Id$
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

#ifndef GMATH_H_
#define GMATH_H_

#include "config.h"
#if defined(HAVE_LIBLAPACK) && defined(HAVE_LIBBLAS) && defined(HAVE_G2C_H)
 /* only include if available */
#include "la.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* brent.cpp */
double brent_iterate(double (*function)(double x), double lower, double upper,
                     int maxIterations);
/* fft.cpp */
int fft(int sign, double *data[2], int size, int cols, int rows);
/* gauss.cpp */
float gauss(int seed);
/* max_pow2.cpp */
long max_pow2(long n);
long min_pow2(long n);
/* rand1.cpp */
float rand1(int seed);
/* del2g.cpp */
int del2g(double *image[2], int size, double width);
/* getg.cpp */
int getg(double width, double *filter[2], int size);
/* eigen.cpp */
int eigen(double **matrix, double **vectors, double *values, int size);
int egvorder2(double *values, double **vectors, long bands);
int transpose2(double **matrix, long bands);
/* jacobi.cpp */
#define MX 9
int jacobi(double matrix[MX][MX], long size, double values[MX],
           double vectors[MX][MX]);
int egvorder(double values[MX], double vectors[MX][MX], long bands);
int transpose(double matrix[MX][MX], long bands);
/* mult.cpp */
int mult(double *v1[2], int size1, double *v2[2], int size2, double *v3[2],
         int size3);

#ifdef __cplusplus
}
#endif

#endif /* GMATH_H_ */
