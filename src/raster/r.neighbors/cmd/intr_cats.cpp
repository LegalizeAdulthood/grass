#include "gis.h"
#include "ncb.h"

int intr_cats (void)
{
    char format[] = "$1% dispersion";
    G_set_cats_fmt (format, 1.0, -1.0, 0.0, 0.0, &ncb.cats);

    return 0;
}
