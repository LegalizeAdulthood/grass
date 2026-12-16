/*
 * Select the spheroid for conversions, convert the current window to
 * latitude and longitude, and project quadrangle vertices.
 * Written by the GRASS Team, Fall of 88, -mh.
 */
#include <cmath>
#include <memory>

#include "quad_structs.h"

QuadProjection::QuadProjection(const Cell_head &window)
{
    if (window.proj == PROJECTION_XY)
        G_fatal_error("Quadrangles require a geographic or projected location");

    /* Geographic regions already use longitude and latitude degrees. */
    char permanent[] = "PERMANENT";
    if (window.proj == PROJECTION_LL && !G_find_file2("", "PROJ_INFO", permanent)) {
        spheroid_name = "latitude/longitude";
        return;
    }

    /* Get the location projection parameters. Keep a copy of its ellipsoid name. */
    const std::unique_ptr<Key_Value, decltype(&G_free_key_value)> keys(
        G_get_projinfo(), G_free_key_value);
    if (!keys)
        G_fatal_error("Unable to read the location PROJ_INFO file");
    const char *ellipsoid = G_find_key_value("ellps", keys.get());
    if (ellipsoid)
        spheroid_name = ellipsoid;
    else {
        double a, es;
        G_get_ellipsoid_parameters(&a, &es);
        char description[100];
        snprintf(description, sizeof(description), "a=%f es=%f", a, es);
        spheroid_name = description;
    }

    if (window.proj == PROJECTION_LL)
        return;

    const std::unique_ptr<Key_Value, decltype(&G_free_key_value)> units(
        G_get_projunits(), G_free_key_value);
    if (!units || pj_get_kv(&location, keys.get(), units.get()) < 0)
        G_fatal_error("Unable to initialize the location projection");

    geographic.pj = pj_latlong_from_proj(location.pj);
    if (!geographic.pj)
        G_fatal_error("Unable to initialize geographic coordinates for the location");
    geographic.meters = 1.0;
    G_strncpy(geographic.proj, "ll", sizeof(geographic.proj) - 1);
}

QuadProjection::~QuadProjection()
{
    if (geographic.pj)
        pj_free(geographic.pj);
    if (location.pj)
        pj_free(location.pj);
}

QuadPoint QuadProjection::to_geographic(QuadPoint point)
{
    if (location.pj && pj_do_proj(&point.x, &point.y, &location, &geographic) < 0)
        G_fatal_error("Unable to convert the window to geographic coordinates");
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
        G_fatal_error("Geographic window coordinates must be finite");

    return {point.x * quad_seconds_per_degree, point.y * quad_seconds_per_degree};
}

QuadPoint QuadProjection::to_location(QuadPoint point)
{
    point.x /= quad_seconds_per_degree;
    point.y /= quad_seconds_per_degree;
    if (location.pj && pj_do_proj(&point.x, &point.y, &geographic, &location) < 0)
        G_fatal_error("Unable to project a quadrangle vertex into the location");
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
        G_fatal_error("Projected quadrangle coordinates must be finite");
    return point;
}

const std::string &QuadProjection::spheroid() const
{
    return spheroid_name;
}

bool QuadProjection::is_geographic() const
{
    return !location.pj;
}
