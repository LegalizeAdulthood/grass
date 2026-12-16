#include "gis.h"
#include "ncb.h"
int
divr_cats (void)
{
    char format[] = "$1 $?different categories$category$";
    G_set_cats_fmt (format, 1.0, 0.0, 0.0, 0.0, &ncb.cats);

    return 0;
}
