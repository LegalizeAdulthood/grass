#ifndef GRASS_SITES_TERRITORY_H
#define GRASS_SITES_TERRITORY_H

#include "site.h"

/* load.cpp */
Site **gu_load_cached_sites(FILE *sites, int compress_strings, int ignore_strings,
                           int quiet, Cell_head *region, int *count);
int site_mem(Site *site, int ignore_strings);
int compress_cached_site(Site *site, int ignore_strings);
int gu_free_cached_sites(Site **sites, int count);

/* main.cpp */
int copy_sitedata(Site *destination, Site *source);

/* territory.cpp */
double distance(double from[2], double to[2]);
double calc_min_territory(double east, double north, double threshold, double increment,
                          FCELL *density, FCELL *distances, Cell_head *region, int quiet);
int write_imap_fromf(int fd, FCELL *values, Cell_head *region);
int write_fmap(FCELL *distances, double radius, Cell_head *region);
int show_box(FCELL *distances, double radius, Cell_head *region, int first_row,
             int first_column, int last_row, int last_column);
int calc_simultaneous_territory(Site **sites, int count, int threshold_field,
                               int increment_field, FCELL *density, FCELL *claims,
                               Cell_head *region, int quiet);

#endif
