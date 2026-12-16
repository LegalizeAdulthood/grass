#pragma once

#include <istream>

#include "Vect.h"
#include "vector_projection.h"

bool reproject_vector_features(Map_info &source, Map_info &destination,
                               VectorProjection &from, VectorProjection &to,
                               const char *name);
bool reproject_vector_attributes(std::istream &source, FILE *destination,
                                 VectorProjection &from, VectorProjection &to);
