#include "measurement_output.h"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <locale>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace
{
const char *heading(Measure kind)
{
    switch (kind)
    {
    case Measure::category: return "cat";
    case Measure::label: return "cat|label";
    case Measure::area: return "cat|area";
    case Measure::length: return "cat|length";
    case Measure::count: return "cat|count";
    case Measure::coordinates: return "cat|x|y";
    }
    throw std::logic_error("Unknown vector measurement");
}

void check_identifier(const std::string &name, bool qualified)
{
    std::size_t at = 0;
    while (at < name.size())
    {
        if (name[at] == '"')
        {
            ++at;
            bool closed = false;
            while (at < name.size())
            {
                if (name[at++] != '"')
                    continue;
                if (at < name.size() && name[at] == '"')
                    ++at;
                else
                {
                    closed = true;
                    break;
                }
            }
            if (!closed)
                break;
        }
        else
        {
            const unsigned char first = name[at++];
            if (!std::isalpha(first) && first != '_')
                break;
            while (at < name.size() &&
                   (std::isalnum(static_cast<unsigned char>(name[at])) || name[at] == '_'))
                ++at;
        }
        if (at == name.size())
            return;
        if (!qualified || name[at++] != '.')
            break;
    }
    throw std::invalid_argument("Invalid or missing SQL identifier: " + name);
}

std::string quote_string(const std::string &text)
{
    // SQL string literals represent an apostrophe with two apostrophes.
    std::string quoted = "'";
    for (char character : text)
    {
        if (character == '\'')
            quoted += '\'';
        quoted += character;
    }
    quoted += '\'';
    return quoted;
}

std::string measurement_number(double value)
{
    if (!std::isfinite(value))
        throw std::runtime_error("A vector measurement is outside the supported range");
    std::ostringstream formatted;
    formatted.imbue(std::locale::classic());
    formatted << std::fixed << std::setprecision(6) << value;
    return formatted.str();
}
}

void write_measurement_report(std::ostream &output, Measure kind,
                              const std::vector<VectorMeasurement> &rows)
{
    output << heading(kind) << '\n';
    for (const VectorMeasurement &row : rows)
    {
        output << row.category;
        switch (kind)
        {
        case Measure::category:
            break;
        case Measure::label:
            output << '|' << row.label;
            break;
        case Measure::area:
        case Measure::length:
            output << '|' << measurement_number(row.first);
            break;
        case Measure::count:
            output << '|' << row.count;
            break;
        case Measure::coordinates:
            output << '|' << measurement_number(row.first)
                   << '|' << measurement_number(row.second);
            break;
        }
        output << '\n';
    }
    if (!output)
        throw std::runtime_error("Unable to write vector measurements");
}

MeasurementSql::MeasurementSql(Measure kind, MeasurementColumns columns)
    : kind_(kind), columns_(std::move(columns))
{
    check_identifier(columns_.table, true);
    check_identifier(columns_.key, false);
    if (kind_ != Measure::category)
        check_identifier(columns_.first, false);
    if (kind_ == Measure::coordinates)
        check_identifier(columns_.second, false);
}

std::string MeasurementSql::select_keys() const
{
    return "SELECT " + columns_.key + " FROM " + columns_.table;
}

std::optional<std::string> MeasurementSql::write(const VectorMeasurement &row) const
{
    const std::string category = std::to_string(row.category);
    if (kind_ == Measure::category)
        return "INSERT INTO " + columns_.table + " (" + columns_.key +
               ") VALUES (" + category + ")";

    std::string value;
    switch (kind_)
    {
    case Measure::area:
    case Measure::length:
        value = measurement_number(row.first);
        break;
    case Measure::count:
        value = std::to_string(row.count);
        break;
    case Measure::label:
        value = quote_string(row.label);
        break;
    case Measure::coordinates:
        // A category shared by two points has no single pair of coordinates.
        if (row.count != 1)
            return std::nullopt;
        value = measurement_number(row.first) + ", " + columns_.second +
                " = " + measurement_number(row.second);
        break;
    case Measure::category:
        throw std::logic_error("Unexpected category update");
    }

    return "UPDATE " + columns_.table + " SET " + columns_.first + " = " + value +
           " WHERE " + columns_.key + " = " + category;
}
