#include "colors.h"
#include "display.h"

char *D_color_list(void)
{
    static char names[] = D_COLOR_LIST;
    return names;
}
