#pragma once

#include "rowio.h"
#include "utm.h"

/* input.c */
int input(char *leading, char *word, char *middle, char *second, char *rest);
/* isnumber.c */
int isnumber(char *text);
/* main.cpp */
int getrow(int fd, char *buffer, int row, int length);
/* output.c */
int output(char *buffer);
/* row_col.cpp */
int row_col(struct UTM *utm, double north, double east, int *row, int *column);
/* utm_value.cpp */
int utm_value(double north, double east, struct UTM *utm, ROWIO *rows);
/* value.cpp */
int value(unsigned char *bytes, int width, int signed_magnitude);
/* warning.c */
int warning(char *buffer, int line, char *message);
