#ifndef GRASS_ROWIO_H
#define GRASS_ROWIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Row callbacks return nonzero on success. A read-only cache can omit putrow. */
typedef int (*ROWIO_CALLBACK)(int fd, char *buf, int row, int len);

typedef struct
{
    int fd;         /* file descriptor for reading */
    int nrows;      /* number of rows to be held in memory */
    int len;        /* buffer length */
    int cur;        /* current row in memory */
    char *buf;      /* current data buf */
    ROWIO_CALLBACK getrow; /* routine to do the row reads */
    ROWIO_CALLBACK putrow; /* routine to do the row writes */

    struct ROWIO_RCB
    {
	char *buf;  /* data buffer */
	int age;    /* for order of access */
	int row;    /* row number */
	int dirty;
    } *rcb;
} ROWIO;

int rowio_fileno(ROWIO *rowio);
void rowio_forget(ROWIO *rowio, int row);
char *rowio_get(ROWIO *rowio, int row);
int rowio_flush(ROWIO *rowio);
int rowio_put(ROWIO *rowio, char *buf, int row);
void rowio_release(ROWIO *rowio);
int rowio_setup(ROWIO *rowio, int fd, int nrows, int len,
                ROWIO_CALLBACK getrow, ROWIO_CALLBACK putrow);

#ifdef __cplusplus
}
#endif

#endif
