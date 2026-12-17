#ifndef GRASS_VECTOR_DATABASE_MEASUREMENT_DATABASE_H
#define GRASS_VECTOR_DATABASE_MEASUREMENT_DATABASE_H

#include "measurement_output.h"

#include <cstddef>
#include <vector>

struct MeasurementUpdate
{
    std::size_t selected = 0;
    std::size_t existing = 0;
    std::size_t missing = 0;
    std::size_t duplicate_coordinates = 0;
    std::size_t updated = 0;
    std::size_t errors = 0;
};

MeasurementUpdate update_database_measurements(const MeasurementSql &sql,
                                                const std::vector<VectorMeasurement> &rows);

#endif
