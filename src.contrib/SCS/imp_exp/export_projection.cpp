#include "export_projection.h"

#include <cstring>

#include "gis.h"

ScsExportProjection::ScsExportProjection(struct Key_Value *projection)
{
    if (!projection)
        return;

    struct Key_Value *units = G_get_projunits();
    if (!units || pj_get_kv(&input_, projection, units) < 0)
        G_fatal_error("Unable to read the current projection and units");
    G_free_key_value(units);

    geographic_.meters = 1.0;
    std::strcpy(geographic_.proj, "ll");
    geographic_.pj = pj_latlong_from_proj(input_.pj);
    if (!geographic_.pj)
        G_fatal_error("Unable to create the geographic projection");
}

ScsExportProjection::~ScsExportProjection()
{
    if (geographic_.pj)
        pj_free(geographic_.pj);
    if (input_.pj)
        pj_free(input_.pj);
}

ScsCoordinate ScsExportProjection::geographic(double x, double y)
{
    if (input_.pj && pj_do_proj(&x, &y, &input_, &geographic_) < 0)
        G_fatal_error("Unable to project a vector coordinate");
    return {x, y};
}
