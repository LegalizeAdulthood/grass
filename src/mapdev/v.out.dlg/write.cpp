#include <cstdlib>
/*
**  Written by Dave Gerdes  6/89
**  US Army Construction Engineering Research Lab
*/
#include "dlg_export_layout.h"
#include "dlg_ascii.h"
#include "export_dlg.h"

#define DEF_MAJOR 999

static int ints_printed = 0;
static int atts_printed = 0;
static int coors_printed = 0;

int start_ints (void)
{
    ints_printed = 0;

    return 0;
}

int write_ints ( FILE *fp,
    int num, plus_t *ptr)
{
    int i;
    for (i = 0 ; i < num ; i++)
    {
	dlg_write_ascii_index(fp, static_cast<int>(ptr[i]));
	ints_printed++;
	if ((ints_printed % 12) == 0)
	    fprintf (fp, "\n"), ints_printed = 0;
    }

    return 0;
}

int end_ints ( FILE *fp)
{
    if (ints_printed % 12)
	fprintf (fp, "\n");

    return 0;
}

int start_att (void)
{
    atts_printed = 0;

    return 0;
}

int write_dlg_att ( FILE *fp,
    int major,int minor)
{
    dlg_write_ascii_index(fp, major);
    dlg_write_ascii_index(fp, minor);
    atts_printed++;
    if ((atts_printed % 6) == 0)
	fprintf (fp, "\n"), atts_printed = 0;

    return 0;
}

int end_att ( FILE *fp)
{
    if (atts_printed % 6)
	fprintf (fp, "\n");

    return 0;
}



int start_coords (void)
{
    coors_printed = 0;

    return 0;
}

int write_coords (
    FILE *fp, int num,
    double *Xptr,double *Yptr)
{
    int i;
    for (i = 0 ; i < num ; i++)
    {
	fprintf (fp, "%12.2f%12.2f", Xptr[i], Yptr[i]);
	coors_printed++;
	if ((coors_printed % 3) == 0)
	    fprintf (fp, "\n"), coors_printed = 0;
    }

    return 0;
}

int end_coords ( FILE *fp)
{
    if (coors_printed % 3)
	fprintf (fp, "\n");

    return 0;
}

#ifdef DEBUG
#include <stdarg.h>
int debugf (const char *format, ...)
{
    va_list a;
    va_start(format,a);
    vfprintf (stderr, format, a);
    va_end(a);

    return 0;
}
#else
int debugf(const char *format, ...)
{
    return 0;
}
#endif
