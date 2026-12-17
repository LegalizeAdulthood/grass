/*
 * Copyright (C) 1994. James Darrell McCauley.  (darrell@mccauley-usa.com)
 * 	                                        http://mccauley-usa.com/
 *
 * This program is free software under the GPL (>=v2)
 * Read the file GPL.TXT coming with GRASS for details.
 */

#ifndef GRASS_SITE_SAMPLE_METHODS_H
#define GRASS_SITE_SAMPLE_METHODS_H

#include "gis.h"

#define NMETHODS 3
#define NEAREST 1
#define BILINEAR 2
#define CUBIC 3

double nearest(int fd, Cell_head window, Categories &cats, double north,
               double east, int usedesc);
double bilinear(int fd, Cell_head window, Categories &cats, double north,
                double east, int usedesc);
double cubic(int fd, Cell_head window, Categories &cats, double north,
             double east, int usedesc);
double scancatlabel(const char *label);
double site_raster_value(DCELL value, Categories &cats, bool use_description);
FILE *opensites(const char *basename, int partition, const char *extension);

#endif
