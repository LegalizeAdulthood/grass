#include "icon.h"
#include "gis.h"

int put_icon(char *name, ICON *icon)
{
    FILE *file = G_fopen_new("icons", name);
    if (!file)
    {
        G_warning("Cannot write icon [%s]", name);
        return -1;
    }
    const int status = write_icon(file, icon, 0);
    const int closed = fclose(file);
    return status == 0 && closed == 0 ? 1 : -1;
}
