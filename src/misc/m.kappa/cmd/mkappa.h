#pragma once

#ifndef GLOBAL
# define GLOBAL extern
# define INIT(x)
#else
# define INIT(x)=x
#endif

#include <cstdlib>
#include "gis.h"
#include <math.h>

GLOBAL int header;
GLOBAL char *input;
GLOBAL char *output;
GLOBAL char *title;
GLOBAL long **mat;
GLOBAL int ncat;

int calc_kappa();
void prn_header();
void readin_data();
