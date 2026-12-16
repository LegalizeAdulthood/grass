#pragma once

#include "readsites.h"

/* univariate statistics structure */
struct ustruct
{
  int n;
  double m, s, cv, skw, skwb, kur, mse, mav, min, q1, med, q3, max;
};
typedef struct ustruct UNIV;

int dblcompare(const void *left, const void *right);
double median(const double values[], int count);
double firstquartile(const double values[], int count);
double thirdquartile(const double values[], int count);
UNIV univariate(Z *sites, int nsites, int verbose, int field);
