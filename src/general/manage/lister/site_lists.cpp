#include <cstdio>
#include "gis.h"

static int lister(char *name, char *mapset, char *title)
{
    *title = '\0';
    if (*name)
    {
        char *map_title = G_get_sites_title(name, mapset);
        std::sprintf(title, "%.60s", map_title);
        G_free(map_title);
    }
    return 0;
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    char element[] = "site_lists";
    return G_list_element(element, "sites",
                          argc > 1 ? argv[1] : nullptr, lister);
}
