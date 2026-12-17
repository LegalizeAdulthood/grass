#ifndef GRASS_VECTOR_DATABASE_MEASUREMENT_OUTPUT_H
#define GRASS_VECTOR_DATABASE_MEASUREMENT_OUTPUT_H

#include "measurements.h"

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

void write_measurement_report(std::ostream &output, Measure kind,
                              const std::vector<VectorMeasurement> &rows);

struct MeasurementColumns
{
    std::string table;
    std::string key;
    std::string first;
    std::string second;
};

class MeasurementSql
{
public:
    MeasurementSql(Measure kind, MeasurementColumns columns);

    bool inserts_categories() const { return kind_ == Measure::category; }
    std::string select_keys() const;
    std::optional<std::string> write(const VectorMeasurement &row) const;

private:
    Measure kind_;
    MeasurementColumns columns_;
};

#endif
