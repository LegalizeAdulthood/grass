#include "export_projection.h"

#include <cstring>

#include "gis.h"
#include "gprojects.h"

void scs_project_corners(struct Key_Value *projection, ScsCoordinate (&corners)[4])
{
    if (!projection)
        return;

    struct Key_Value *units = G_get_projunits();
    struct pj_info input = {};
    if (!units || pj_get_kv(&input, projection, units) < 0)
        G_fatal_error("Unable to read the current projection and units");
    G_free_key_value(units);

    struct pj_info geographic = {};
    geographic.meters = 1.0;
    std::strcpy(geographic.proj, "ll");
    geographic.pj = pj_latlong_from_proj(input.pj);
    if (!geographic.pj)
        G_fatal_error("Unable to create the geographic projection");

    for (ScsCoordinate &corner : corners)
        if (pj_do_proj(&corner.x, &corner.y, &input, &geographic) < 0)
            G_fatal_error("Unable to project the vector map bounds");

    pj_free(geographic.pj);
    pj_free(input.pj);
}
