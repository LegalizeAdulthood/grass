#pragma once

#include "gis.h"

/* dots.cpp */
int dots(const char *old, char *text, int length);
/* makemask.c */
int makemask(void);
int hitreturn(void);
/* maketable.cpp */
int maketable(struct Categories *cats, long *table, int mask);
