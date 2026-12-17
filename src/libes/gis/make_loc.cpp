/******************************************************************************
 *
 * Project:  libgrass
 * Purpose:  Function to create a new location automatically given a
 *           "Cell_head", PROJ_INFO and PROJ_UNITS information.
 * Author:   Frank Warmerdam, warmerda@pobox.com
 *
 ******************************************************************************
 * Copyright (c) 2000, Frank Warmerdam
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 ******************************************************************************
 *
 */

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include "gis.h"

namespace fs = std::filesystem;

/*
 * Returns 0 on success.
 * Returns -1 to indicate a system error (check errno).
 */
int G_internal_make_location(char *location_name, struct Cell_head *wind,
                             struct Key_Value *proj_info,
                             struct Key_Value *proj_units, FILE *report_file)
{
    if (!wind || !location_name || G_legal_filename(location_name) < 0)
        return -1;

    /* Create the location directory under the GIS database. */
    const fs::path location = fs::path(G_gisdbase()) / location_name;
    const fs::path permanent = location / "PERMANENT";
    std::error_code error;
    if (!fs::create_directory(location, error))
        return -1;

    /* Prepare the complete mapset before exposing it as PERMANENT. */
    const fs::path staging = location / ".creating";
    if (!fs::create_directory(staging, error)) {
        fs::remove(location, error);
        return -1;
    }
    const auto write_file = [&staging](const char *name, const auto &write) {
        const std::string path = (staging / name).string();
        FILE *file = fopen(path.c_str(), "w");
        if (!file)
            return false;
        const bool written = write(file);
        const bool closed = fclose(file) == 0;
        return written && closed;
    };
    const auto write_window = [wind](FILE *file) {
        return G_write_Cell_head(file, wind, 0) == 1;
    };
    const auto remove_staging = [&]() {
        fs::remove_all(staging, error);
        fs::remove(location, error);
    };

    /* Create the default and current windows in the new PERMANENT mapset. */
    if (!write_file("DEFAULT_WIND", write_window) ||
        !write_file("WIND", write_window)) {
        remove_staging();
        return -1;
    }

    /* Write PROJ_INFO and PROJ_UNITS if available. */
    if ((proj_info && !write_file("PROJ_INFO", [proj_info](FILE *file) {
            return G_fwrite_key_value(file, proj_info) == 0;
        })) ||
        (proj_units && !write_file("PROJ_UNITS", [proj_units](FILE *file) {
            return G_fwrite_key_value(file, proj_units) == 0;
        }))) {
        remove_staging();
        return -2;
    }
    fs::rename(staging, permanent, error);
    if (error) {
        remove_staging();
        return -1;
    }

    /* Make the new location and mapset current. */
    G_setenv_in_memory("LOCATION_NAME", location_name);
    G_setenv_in_memory("MAPSET", "PERMANENT");
    return 0;
}

int G_make_location(char *location, struct Cell_head *window,
                    struct Key_Value *projection, struct Key_Value *units,
                    FILE *report)
{
    if (G_internal_make_location(location, window, projection, units, report) == 0)
        return 0;
    G_fatal_error("Cannot create location <%s>", location);
    return -1;
}

int G_compare_projections(struct Key_Value *projection1, struct Key_Value *units1,
                          struct Key_Value *projection2, struct Key_Value *units2)
{
    /* Check whether both sets describe the same projection. */
    const char *first = projection1 ? G_find_key_value("proj", projection1) : nullptr;
    const char *second = projection2 ? G_find_key_value("proj", projection2) : nullptr;
    if (((first == nullptr) != (second == nullptr)) || (first && G_strcasecmp(first, second) != 0))
        return -1;

    /* Verify the linear unit translation to meters. */
    const char *meters1 = units1 ? G_find_key_value("meters", units1) : nullptr;
    const char *meters2 = units2 ? G_find_key_value("meters", units2) : nullptr;
    if (meters1 && meters2 && atof(meters1) != atof(meters2))
        return -2;

    /* Compare the semi-major axis of the ellipsoid when both provide it. */
    const char *axis1 = projection1 ? G_find_key_value("a", projection1) : nullptr;
    const char *axis2 = projection2 ? G_find_key_value("a", projection2) : nullptr;
    if (axis1 && axis2 && std::abs(atof(axis1) - atof(axis2)) > 0.000001)
        return -4;

    /* UTM zones must also agree. */
    if (first && G_strcasecmp(first, "utm") == 0) {
        const char *zone1 = projection1 ? G_find_key_value("zone", projection1) : nullptr;
        const char *zone2 = projection2 ? G_find_key_value("zone", projection2) : nullptr;
        if (zone1 && zone2 && atoi(zone1) != atoi(zone2))
            return -5;
    }
    return 1;
}
