#ifndef GRASS_VECTOR_DATABASE_MEASUREMENTS_H
#define GRASS_VECTOR_DATABASE_MEASUREMENTS_H

#include "gis.h"
#include "Vect.h"

#include <cstddef>
#include <string>
#include <vector>

enum class Measure { category, label, area, length, count, coordinates };
enum class MeasureUnits { meters, feet, kilometers, miles, acres, hectares };

struct VectorMeasurement
{
    CELL category;
    std::size_t count;
    double first;
    double second;
    std::string label;
};

std::vector<VectorMeasurement> measure_vector(Map_info &map, int types, Measure kind,
                                               MeasureUnits units, Categories *labels);

#endif
