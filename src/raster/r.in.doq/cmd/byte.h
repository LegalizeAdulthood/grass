#ifndef GRASS_DOQ_HEADER_H
#define GRASS_DOQ_HEADER_H

#include "gis.h"

extern int bytecount;
int gethead(FILE *stream, struct Cell_head *header, int primary, char name[]);
int get_newhead(FILE *stream, struct Cell_head *header, int primary, char name[]);

#endif
