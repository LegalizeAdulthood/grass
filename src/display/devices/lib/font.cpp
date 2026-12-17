#include <stdio.h>
#include <gis/gis_fd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "gis.h"
#include "driverlib.h"

static long *index, nchars;
static unsigned char *font;
static int first = 1;
static int X_copy(unsigned char *target, unsigned char *source, int count);


int init_font(char *filename)
{
    int file, size;
    long offset;

    if (first) {
        font = NULL;
        index = NULL;
        first = 0;
    }
    file = gis_fd_open(filename, O_RDONLY);
    if (file < 0)
        return (-1);

     /* First record: an offset to the number of character in the
         font.	*/
    gis_fd_read(file, (char *) &offset, sizeof(offset));

    /* Read entire font into memory */
    gis_fd_seek(file, 0L, 0);
    if (font != NULL)
        free((char *) font);
    font = (unsigned char *) G_malloc((size_t) offset);
    if (font == NULL) {
        perror("insufficient memory for font");
        exit(-1);
    }
    if ((size=gis_fd_read(file, (char *) font, (int) offset)) != (int) offset) {
        fprintf (stdout,"can't read font! %d bytes read\n",size);
        exit(-1);
    }
    /* Read font index into memory */
    gis_fd_seek(file, offset, 0);
    gis_fd_read(file, (char *) &nchars, sizeof nchars);
    size = nchars * sizeof(*index);
    if (index != NULL)
        free((char *) index);
    index = (long *) G_malloc((size_t) size);
    if (index == NULL) {
        perror("insufficient memory for index");
        exit(-1);
    }
    if (gis_fd_read(file, (char *) index, size) != size) {
        fprintf (stdout,"can't read index!\n");
        exit(0);
    }
    gis_fd_close(file);
    return 0;
}

int get_char_vects(
unsigned char achar,
int *n,
unsigned char **X,
unsigned char **Y)
{
    unsigned char *work_point;
    int i;

    if (font == NULL) {
        *n = 0;
        return 1;
    }
    i = (int) achar - 040;   /* translate achar to char# in font index */
    if (i < 1 || i >= nchars) {
        *n = 0;
        return 1;
    }
    work_point = font + index[i];

    /* n = *((int *) work_point) ; */
    /* alignment problem, resolve by copying pseudo int to int variable */
    X_copy((unsigned char *)n, work_point, sizeof(int));

    *X = work_point + sizeof(int);
    *Y = *X + *n;

    return 0;
}

static int X_copy( unsigned char *a,unsigned char *b, int n)
{
    while (n-- > 0)
        *a++ = *b++;
    return 0;
}
