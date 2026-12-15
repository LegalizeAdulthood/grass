#include "gis.h"
#include "Paintlib.h"

char *Ppainter_name (void)
{
    return G_getenv ("PAINTER");
}
