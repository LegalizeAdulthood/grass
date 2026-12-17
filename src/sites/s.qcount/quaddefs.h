/*
 * Copyright (C) 1994-1995. James Darrell McCauley. (darrell@mccauley-usa.com)
 * 	                          http://mccauley-usa.com/
 *
 * This program is free software under the GPL (>=v2)
 * Read the file GPL.TXT coming with GRASS for details.
 */
#ifndef GRASS_SITE_QUADRATS_H
#define GRASS_SITE_QUADRATS_H

#include "site.h"

int *count_sites(SITE_XYZ *quadrats, int count, int *totals, double radius,
                 SITE_XYZ *sites, int site_count);
SITE_XYZ *find_quadrats(int count, double radius, Cell_head window, int verbose);
void qindices(int *counts, int count, double *fisher, double *david,
              double *douglas, double *lloyd, double *lloydip, double *morisita);

#endif
