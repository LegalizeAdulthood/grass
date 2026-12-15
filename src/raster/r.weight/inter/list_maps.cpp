#include <stdio.h>
#include "gis.h"

int list_maps (void)
{
    char element[] = "cell";
    char label[] = "CELL";
    char any_mapset[] = "";
    G_list_element(element, label, any_mapset, NULL);

    return 0;
}
