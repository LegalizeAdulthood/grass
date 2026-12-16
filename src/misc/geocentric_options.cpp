#include <string.h>
#include "gis.h"
#include "geocentric_options.h"

char *spheroid_list (void)
{
    size_t len = 1;
    int n;
    char *list;
    char *name;

    for (n=0; (name = G_ellipsoid_name(n)) != NULL; n++)
	len += strlen(name)+1;
    list = static_cast<char *>(G_malloc(len));
    *list = 0;
    for (n=0; (name = G_ellipsoid_name(n)) != NULL; n++)
    {
	if (n) strcat (list, ",");
	strcat (list, name);
    }
    return list;
}
