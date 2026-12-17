#pragma once

#include "gis.h"

/*  VRML VERSION - only 1.0 currently supported
#define VRML2
*/

/* These were making editing awkward */
/* open square bracket */
#define OSB "["
/* closed square bracket */
#define CSB "]"

/* open curley bracket */
#define OCB "{"
/* closed curley bracket */
#define CCB "}"

typedef int FILEDESC;

/* main.cpp */
int init_coordcnv(double exag, struct Cell_head *window, double minimum, double maximum);
int do_coordcnv(double *coordinate, int axis);

/* vrml.cpp */
void vrml_putline(int indent, FILE *output, const char *text);
void vrml_begin(FILE *output);
void vrml_end(FILE *output);

/* put_grid.cpp */
void vrml_put_grid(FILE *output, struct Cell_head *window,
                   FILEDESC elevation, FILEDESC colors, struct Colors *palette,
                   int color_ok, int rows, int columns, int quiet);

/* put_view.cpp */
void vrml_put_view(FILE *output, struct G_3dview *view);
