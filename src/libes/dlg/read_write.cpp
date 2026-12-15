#include <stdio.h>
#include <stdlib.h>
#include "dlg.h"
#define FGET 		fgets(buff,80,file)

int dlg_read_int(
	FILE *file ,
	int num ,
	int **buf )
{
	*buf = NULL;
	if (num < 0)
	    return -1;
	if (num == 0)
	    return 0;
	*buf = static_cast<int *>(calloc(num, sizeof(int)));
	if (*buf == NULL)
	{
		fprintf(stderr,"ERROR: insufficient memory\n") ;
		return(-1) ;
	}

	if (fread(*buf, sizeof(**buf), num, file) != static_cast<size_t>(num)) {
	    free(*buf);
	    *buf = NULL;
	    return -1;
	}

	return(0) ;
}

int dlg_write_int (
	FILE *file ,
	int num ,
	int *buf)
{
	if (num < 0 || fwrite(buf, sizeof(*buf), num, file) != static_cast<size_t>(num))
		return(-1) ;

	return(0) ;
}

int dlg_write_double(
	FILE *file ,
	int num ,
	double *buf )
{
	if (num < 0 || fwrite(buf, sizeof(*buf), num, file) != static_cast<size_t>(num))
		return(-1) ;

	return(0) ;
}
