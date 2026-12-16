#pragma once

/*@(#)ply_to_cll.h	2.1   6/26/87*/
#include <stdio.h>

#define POSITIVE	1
#define NEGATIVE	-1
#define ZERO		0
#define INFINITE	2
#define AREA	0
#define LINE	1
#define DOTS	2

#define MAX_VERTICIES	12288

struct element
{
	int row ;
	float col ;
} ;
void do_dots(double xarray[], double yarray[], int num_verticies, int category);
void do_line(double xarray[], double yarray[], int num_verticies, int category);
void find_area(double xarray[], double yarray[], int num_verticies, element xy[], int *num_points);
void save_area(element xy[], int num_points, int category);
void set_limits(int numrows, int numcols);
void write_record(int row, float first_cell, float last_cell, int category);
void write_end_record(int row, int first_cell, int last_cell, int category);
void yadjust(double yarray[], int num_verticies);
