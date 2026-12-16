#include "list.h"

char *find(int n, char *name, char *mapset)
{
    return G_find_file(list[n].element[0], name, mapset);
}
