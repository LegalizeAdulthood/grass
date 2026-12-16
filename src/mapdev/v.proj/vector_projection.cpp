#include <cmath>
#include <memory>

#include "gis.h"
#include "vector_projection.h"

VectorProjection::VectorProjection(const char *role)
{
    /* Read projection metadata from the currently selected location. */
    const std::unique_ptr<Key_Value, decltype(&G_free_key_value)> keys(
        G_get_projinfo(), G_free_key_value);
    const std::unique_ptr<Key_Value, decltype(&G_free_key_value)> units(
        G_get_projunits(), G_free_key_value);
    if (!keys || !units || pj_get_kv(&parameters, keys.get(), units.get()) < 0 || !parameters.pj)
        G_fatal_error("Unable to initialize the %s vector projection", role);
}

VectorProjection::~VectorProjection()
{
    pj_free(parameters.pj);
}

bool VectorProjection::project_to(VectorProjection &destination, double &x, double &y)
{
    return pj_do_proj(&x, &y, &parameters, &destination.parameters) >= 0 &&
           std::isfinite(x) && std::isfinite(y);
}

void VectorProjection::print_parameters(VectorProjection &destination)
{
    pj_print_proj_params(&parameters, &destination.parameters);
}

int VectorProjection::zone() const
{
    return parameters.zone;
}
