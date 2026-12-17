#include <cmath>
#include <stdio.h>
#include "local_proto.h"

static int basex, basey ;
static int curx, cury ;
static int move(int x, int y);
static int draw(int x, int y);

static int drawchar (
    float size , float sinrot, float cosrot , char character)
{
    char *X, *Y;
    float ax, ay ;
    int i,n;
    int x, y;
    int (*Do)(int x, int y);


    if (size <= 0) size = 2 ;


    x = basex ;  y = basey ;
    get_font_char (character, &n, &X, &Y);

#ifdef DEBUG
fprintf (stdout,"drawchar(%c) basex=%d, basey=%d\n", character, basex, basey);
#endif

    Do = move;
    for (i = 1; i < n; i++)
    {
	if (X[i] == ' ')
	{
	    Do = move;
	    continue;
	}
	ax = size * (10 + X[i] - 'R');
	ay = size * (10 - Y[i] + 'R');
        (*Do)(x + (int) (ax * cosrot - ay * sinrot),
            y - (int) (ax * sinrot + ay * cosrot)) ;
	Do = draw;
    }

/* The right bearing determines variable character spacing. */
    ax = size * (10 + (n > 0 ? Y[0] : X[1]) - 'R');
    ay = 0.0;
    move(x + (int) (ax * cosrot - ay * sinrot),
            y - (int) (ax * sinrot + ay * cosrot)) ;

    return 0;
}

static int draw (int x,int y)
{
#ifdef DEBUG
fprintf (stdout," draw(%d,%d->%d,%d)\n", curx, cury, x, y);
#endif
    text_line (curx, cury, x, y) ;   /* see draw_text.c */
    curx = x ;  cury = y ;

    return 0;
}

static int move (int x,int y)
{
#ifdef DEBUG
fprintf (stdout," move(%d,%d->%d,%d)\n", curx, cury, x, y);
#endif
    curx = x ;  cury = y ;

    return 0;
}

# define RpD ((2 * 3.1415926535897932384626434) / 360.0) /* radians/degree */
# define D2R(d) ((double)(d * RpD))         /* degrees->radians */


int
graph_char (int *x, int *y, double size, double rotation, int achar)
{
    float sinrot = sin (D2R (rotation)), cosrot = cos (D2R (rotation)) ;
    curx = basex = *x ;
    cury = basey = *y ;
    drawchar (size, sinrot, cosrot, achar) ;
    *x = curx ;
    *y = cury ;

    return 0;
}

/* this next routine is not used by Pmap */
int
graph_text (int *x, int *y, double size, double rotation, char *string)
{
    float sinrot = sin (D2R (rotation)), cosrot = cos (D2R (rotation)) ;
    curx = basex = *x ;
    cury = basey = *y ;
    do {
        drawchar (size, sinrot, cosrot, *string++) ;
        basex = curx ; basey = cury ;
    } while(*string != 00) ;
    *x = curx ;
    *y = cury ;

    return 0;
}
