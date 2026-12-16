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

/* bseg_close.cpp */
int bseg_close(BSEG *cache);
/* bseg_get.cpp */
int bseg_get(BSEG *cache, CELL *value, int row, int col);
/* bseg_open.cpp */
int bseg_open(BSEG *cache, int tile_rows, int tile_cols, int capacity);
/* bseg_put.cpp */
int bseg_put(BSEG *cache, CELL *value, int row, int col);
/* bseg_read.cpp */
int bseg_read_cell(BSEG *cache, char *name, char *mapset);
/* bseg_write.cpp */
int bseg_write_cellfile(BSEG *cache, char *name);
/* cseg_close.cpp */
int cseg_close(CSEG *cache);
/* cseg_get.cpp */
int cseg_get(CSEG *cache, int row, int col, CELL *value);
/* cseg_open.cpp */
int cseg_open(CSEG *cache, int tile_rows, int tile_cols, int capacity);
/* cseg_put.cpp */
int cseg_put(CSEG *cache, int row, int col, CELL value);
/* cseg_read.cpp */
int cseg_read_cell(CSEG *cache, char *name, char *mapset);
/* cseg_write.cpp */
int cseg_write_cellfile(CSEG *cache, char *name);
