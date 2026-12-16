/* @(#)r.proj.h	v1.2 - 27 Jun 1995 	-emes- */

#ifndef R_PROJ_H
#define R_PROJ_H

typedef void (*func)(FCELL **buffer, void *value, int type,
                                    double *col, double *row, struct Cell_head *region);

struct menu
{
    func method;	/* routine to interpolate new value	 */
    const char *name;  	/* method name				 */
    const char *text;		/* menu display - full description	 */
};

extern void bordwalk(struct Cell_head *from, struct Cell_head *to,
                     struct pj_info *source, struct pj_info *target);
extern FCELL **readcell(int fd);
/* declare resampling methods */
/* bilinear.cpp */
extern void p_bilinear(FCELL **buffer, void *value, int type,
                                    double *col, double *row, struct Cell_head *region);
/* cubic.cpp */
extern void p_cubic(FCELL **buffer, void *value, int type,
                                    double *col, double *row, struct Cell_head *region);
/* nearest.cpp */
extern void p_nearest(FCELL **buffer, void *value, int type,
                                    double *col, double *row, struct Cell_head *region);

#endif
