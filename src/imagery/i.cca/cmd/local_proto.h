#ifndef GRASS_CCA_PROTO_H
#define GRASS_CCA_PROTO_H

/* matrix.cpp */
int product(double values[MX], double weight, double matrix[MX][MX], int bands);
int setdiag(double eigenvalues[MX], int bands, double diagonal[MX][MX]);
int getsqrt(double covariance[MX][MX], int bands, double diagonal[MX][MX],
            double eigenvectors[MX][MX]);
int solveq(double result[MX][MX], int bands, double within[MX][MX], double between[MX][MX]);
int matmul(double result[MX][MX], double left[MX][MX], double right[MX][MX], int bands);
/* stats.cpp */
int within(double sample_count, int classes, double samples[MC],
           double covariance[MC][MX][MX], double result[MX][MX], int bands);
int between(double sample_count, int classes, double samples[MC],
            double means[MC][MX], double result[MX][MX], int bands);
/* transform.cpp */
int transform(int inputs[MX], int outputs[MX], int rows, int columns,
              double eigenvectors[MX][MX], int bands, CELL minimum[MX], CELL maximum[MX]);

#endif
