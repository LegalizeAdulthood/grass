#include "icon.h"
#include "gis.h"

int get_icon(char *name, char *mapset, ICON *icon)
{
    FILE *file = G_fopen_old("icons", name, mapset);
    if (!file)
    {
        G_warning("Cannot read icon [%s] in [%s]", name, mapset);
        return -1;
    }
    const int status = read_icon(file, icon);
    fclose(file);
    return status == 0 ? 1 : -1;
}
