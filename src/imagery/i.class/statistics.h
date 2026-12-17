#ifndef GRASS_I_CLASS_STATISTICS_H
#define GRASS_I_CLASS_STATISTICS_H

struct One_Sig;

#define MEAN(b)  (Band_sum[b] / np)
#define VAR(b1, b2)  (Band_product[b1][b2] - Band_sum[b1] * Band_sum[b2] / np)

extern int *Band_min, *Band_max;
extern float *Band_sum;
extern float **Band_product;
extern int **Band_histo;
extern int np;

void assign_signature(One_Sig &signature, int nbands);

#endif
