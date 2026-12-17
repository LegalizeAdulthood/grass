/*
 * Copyright (C) 1994. James Darrell McCauley.  (darrell@mccauley-usa.com)
 * 	                                        http://mccauley-usa.com/
 *
 * This program is free software under the GPL (>=v2)
 * Read the file GPL.TXT coming with GRASS for details.
 */

#define min(a,b) ((a) <= (b) ? (a) : (b))

/* clock cycle for machine */
#define CYCLE 2.9e-9 /* cycle for SX-3: */
/* #define CYCLE 6.0e-9 .* cycle for Y-MP: */
/* #define CYCLE 3.2e-9 .* cycle for VP2200 */


struct klotz0 {
    double buff[607];
    int ptr;
};

struct klotz1 {
    double xbuff[1024];
    int first, xptr;
};

/* clicker.c */
int G_clicker(void);
/* fische.c */
int fische(int count, double *mean, int *samples);
/* myrng.c */
int myrng(double *numbers, int count,
          int (*generator)(int count, double *samples), double first, double second);
/* normal00.c */
int normal00(void);
/* normalen.c */
int normalen(int count, double *samples);
/* normalrs.c */
int normalrs(double *state);
/* normalsv.c */
int normalsv(double *state);
/* zufall.c */
int zufall(int count, double *samples);
/* zufalli.c */
int zufalli(int *seed);
/* zufallrs.c */
int zufallrs(double *state);
/* zufallsv.c */
int zufallsv(double *state);
