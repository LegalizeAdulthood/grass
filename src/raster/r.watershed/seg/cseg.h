#pragma once

#include "gis.h"
#include "segment.h"

#define CSEG struct _c_s_e_g_
CSEG
{
	SEGMENT	seg;         /* segment structure */
	int	fd;          /* fd for reading/writing segment file */
	char	*filename;   /* name of segment file */
	char	*name;       /* cell file read into segment file */
	char	*mapset;
} ;

#define DSEG struct _d_s_e_g_
DSEG
{
	SEGMENT	seg;         /* segment structure */
	int	fd;          /* fd for reading/writing segment file */
	char	*filename;   /* name of segment file */
	char	*name;       /* cell file read into segment file */
	char	*mapset;
} ;

#define BSEG struct _b_s_e_g_
BSEG
{
	SEGMENT	seg;         /* segment structure */
	int	fd;          /* fd for reading/writing segment file */
	char	*filename;   /* name of segment file */
	char	*name;       /* cell file read into segment file */
	char	*mapset;
} ;

#define SSEG struct _s_s_e_g_
SSEG
{
	SEGMENT	seg;         /* segment structure */
	int	fd;          /* fd for reading/writing segment file */
	char	*filename;   /* name of segment file */
} ;
/* bseg_close.c */
int bseg_close(BSEG *bseg);
/* bseg_get.c */
int bseg_get(BSEG *bseg, CELL *value, int row, int col);
/* bseg_open.c */
int bseg_open(BSEG *bseg, int srows, int scols, int nsegs_in_memory);
/* bseg_put.c */
int bseg_put(BSEG *bseg, CELL *value, int row, int col);
/* bseg_read.c */
int bseg_read_cell(BSEG *bseg, char *map_name, char *mapset);
/* bseg_write.c */
int bseg_write_cellfile(BSEG *bseg, char *map_name);
/* cseg_close.c */
int cseg_close(CSEG *cseg);
/* cseg_get.c */
int cseg_get(CSEG *cseg, CELL *value, int row, int col);
/* cseg_open.c */
int cseg_open(CSEG *cseg, int srows, int scols, int nsegs_in_memory);
/* cseg_put.c */
int cseg_put(CSEG *cseg, CELL *value, int row, int col);
/* cseg_read.c */
int cseg_read_cell(CSEG *cseg, char *map_name, char *mapset);
/* cseg_write.c */
int cseg_write_cellfile(CSEG *cseg, char *map_name);
/* dseg_close.c */
int dseg_close(DSEG *dseg);
/* dseg_get.c */
int dseg_get(DSEG *dseg, double *value, int row, int col);
/* dseg_open.c */
int dseg_open(DSEG *dseg, int srows, int scols, int nsegs_in_memory);
/* dseg_put.c */
int dseg_put(DSEG *dseg, double *value, int row, int col);
/* dseg_read.c */
int dseg_read_cell(DSEG *dseg, char *map_name, char *mapset);
/* dseg_write.c */
int dseg_write_cellfile(DSEG *dseg, char *map_name);
/* seg_close.c */
int seg_close(SSEG *sseg);
/* seg_get.c */
int seg_get(SSEG *sseg, char *value, int row, int col);
/* seg_open.c */
int seg_open(SSEG *sseg, int nrows, int ncols, int row_in_seg, int col_in_seg, int nsegs_in_memory, int size_struct);
/* seg_put.c */
int seg_put(SSEG *sseg, char *value, int row, int col);
/* sseg_close.c */
int seg_close(SSEG *sseg);
/* sseg_get.c */
int seg_get(SSEG *sseg, char *value, int row, int col);
/* sseg_open.c */
int seg_open(SSEG *sseg, int nrows, int ncols, int row_in_seg, int col_in_seg, int nsegs_in_memory, int size_struct);
/* sseg_put.c */
int seg_put(SSEG *sseg, char *value, int row, int col);
