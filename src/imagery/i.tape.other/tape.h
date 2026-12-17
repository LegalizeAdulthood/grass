#pragma once

#include "imagery.h"

#define BIL 1
#define BSQ1 2
#define BSQ2 3

#ifndef GLOBAL
#define GLOBAL extern
#endif

GLOBAL int *wantband;
GLOBAL int nbands;
GLOBAL int tapebufsize;
GLOBAL int skipfiles;
GLOBAL int skiprecords;
GLOBAL int skipbytes;
GLOBAL int bandsize;
GLOBAL int format;
GLOBAL int blocking_factor;
GLOBAL int firstrow, lastrow;
GLOBAL int firstcol, lastcol;

GLOBAL struct Tape_Info tape_info;

int ask_format(void);
int ask_window(void);
bool extract(int tape);
