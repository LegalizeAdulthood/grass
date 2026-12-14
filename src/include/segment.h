#ifndef GRASS_SEGMENT_H
#define GRASS_SEGMENT_H

#include <config.h>

#include <sys/types.h>

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

#ifndef SEEK_OFFSET
#ifdef HAVE_IO_H
#define SEEK_OFFSET _off_t
#else
#define SEEK_OFFSET off_t
#endif
#endif

typedef struct
{
    int open;		/* open flag */
    int nrows;		/* rows in original data */
    int ncols;		/* cols in original data */
    int len;            /* bytes per data value */
    int srows;          /* rows in segments */
    int scols;          /* cols in segments */
    int size;		/* size in bytes of a segment */
    int spr;		/* segments per row */
    int spill;		/* cols in last segment in row */
    int fd ;            /* file descriptor to read/write segment */
    struct SEGMENT_SCB	/* control blocks */
    {
	char *buf ;	/* data buffer */
	char dirty ;	/* dirty flag */
	int age;	/* for order of access */
	int n;		/* segment number */
    } *scb ;
    int nseg;		/* number of segments in memory */
    int cur;		/* last accessed segment */
    SEEK_OFFSET offset;	/* offset of data past header */
} SEGMENT ;

#ifndef _GRASS_GIS_LIB
#include "gis.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

int segment_address(SEGMENT *segment, int row, int col, int *number, int *index);
int segment_flush(SEGMENT *segment);
/* Format, init, and setup set binary descriptor mode where supported. */
int segment_format(int fd, int nrows, int ncols, int srows, int scols, int len);
int segment_format_nofill(int fd, int nrows, int ncols, int srows, int scols, int len);
/*  int segment_get( SEGMENT *,int *, int, int); */
int segment_get(SEGMENT *segment, void *buffer, int row, int col);
/*  int segment_get_row (SEGMENT *, CELL *, int); */
int segment_get_row(SEGMENT *segment, void *buffer, int row);
int segment_init(SEGMENT *segment, int fd, int nseg);
int segment_pagein(SEGMENT *segment, int number);
int segment_pageout(SEGMENT *segment, int slot);
/*  int segment_put ( SEGMENT *,int *,int,int); */
int segment_put(SEGMENT *segment, void *buffer, int row, int col);
/*  int segment_put_row (SEGMENT *,CELL *,int); */
int segment_put_row(SEGMENT *segment, void *buffer, int row);
int segment_release(SEGMENT *segment);
int segment_seek(SEGMENT *segment, int number, int index);
int segment_setup(SEGMENT *segment);

#ifdef __cplusplus
}
#endif

#endif
