#ifndef GRASS_SMAP_BOUMAN_H
#define GRASS_SMAP_BOUMAN_H

#include <math.h>
#include <string.h>
#include "gis.h"

#define LIKELIHOOD float

struct files
{
    int output_fd;
    struct Categories output_labels;

    int *band_fd;
    int nbands;

    CELL *cellbuf;
    char *isdata;
};

struct parms
{
    char *output_map;
    char *group;
    char *subgroup;
    char *sigfile;
    int blocksize;
    int quiet;
    int ml;
};
/* parse.c */
int parse(int argc, char *argv[], struct parms *options);
/* closefiles.c */
int closefiles(struct parms *options, struct files *input);
/* openfiles.c */
int openfiles(struct parms *options, struct files *input);
/* Suboutines in alpha_max.cpp */
void alpha_max(double ***statistics, double *alpha, int classes, double tolerance);
void line_search(double ***statistics, double *alpha, int classes,
                 double *direction, double tolerance);
int normalize(double values[3]);
double func(double parameter);
double log_like(double ***statistics, double alpha[3], int classes);
void gradient(double result[3], double ***statistics, double alpha[3], int classes);

/* Subroutines in multialloc.cpp */
char *multialloc(unsigned int element_size, int depth, ...);
void multifree(char *array, int depth);
unsigned char **get_img(int width, int height, int element_size);
void free_img(unsigned char **image);

/* Subroutine in solve.cpp */
double solve(double (*function)(double parameter), double start, double end,
             double tolerance, int *status);

/* Subroutine in eigen.cpp */
int eigen(double **matrix, double *values, int size);

/* Subroutine in invert.cpp */
int invert(double **matrix, int size);

#ifdef GRASS_IMAGERY_H
int segment(struct SigSet *signatures, struct parms *options, struct files *input);
/* read_sig.c */
int read_signatures(struct parms *options, struct SigSet *signatures);
/* labels.c */
int create_output_labels(struct SigSet *signatures, struct files *input);
/* write_img.c */
int write_img(unsigned char **image, const unsigned char *present,
              int width, int height, struct SigSet *signatures,
              struct parms *options, struct files *input);
#endif

/*  Look for prototypes that use the Region structure in region.h */

#endif
