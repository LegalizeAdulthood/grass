/*************************************************************
* I_list_elev (full)
*************************************************************/
#include "imagery.h"
#include "ortholib.h"

int I_list_elev(int full)
{
    G_list_element("cell", "raster", G_mapset(), nullptr);
    fprintf(stderr, "Hit RETURN to continue -->");
    char reply[1024];
    return fgets(reply, sizeof(reply), stdin) != nullptr;
}
