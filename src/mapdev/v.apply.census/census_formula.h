#ifndef GRASS_CENSUS_FORMULA_H
#define GRASS_CENSUS_FORMULA_H

#include "census_record.h"

#include <functional>
#include <string_view>

using CensusFormula = std::function<long double(const CensusRecord &record)>;

CensusFormula compile_census_formula(std::string_view formula, CensusFormat format);

#endif
