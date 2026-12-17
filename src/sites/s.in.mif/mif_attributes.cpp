#include "mif_attributes.h"

#include <cmath>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace
{
std::vector<std::string> split_fields(const std::string &line, char delimiter)
{
    std::vector<std::string> fields;
    std::size_t position = 0;
    for (;;)
    {
        std::string field;
        if (position < line.size() && line[position] == '"')
        {
            ++position;
            for (;;)
            {
                if (position == line.size())
                    throw std::runtime_error("Unterminated quoted MID field");
                const char value = line[position++];
                if (value != '"')
                    field.push_back(value);
                else if (position < line.size() && line[position] == '"')
                {
                    ++position;
                    field.push_back('"');
                }
                else
                    break;
            }
            while (position < line.size() && line[position] != delimiter &&
                   (line[position] == ' ' || line[position] == '\t'))
                ++position;
            if (position < line.size() && line[position] != delimiter)
                throw std::runtime_error("Unexpected text after quoted MID field");
        }
        else
        {
            const std::size_t end = line.find(delimiter, position);
            field = line.substr(position, end - position);
            position = end == std::string::npos ? line.size() : end;
        }
        fields.push_back(std::move(field));
        if (position == line.size())
            return fields;
        ++position;
    }
}

double mid_number(const std::string &field)
{
    if (field.find_first_not_of(" \t") == std::string::npos)
        return 0.0;

    std::istringstream source(field);
    source.imbue(std::locale::classic());
    double value = 0.0;
    if (!(source >> value) || !std::isfinite(value) || !(source >> std::ws).eof())
        throw std::runtime_error("Invalid numeric MID field");
    return value;
}
}

std::vector<MifAttributes> read_mid_attributes(std::istream &input,
                                               const MifHeader &header)
{
    std::vector<MifAttributes> rows;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        try
        {
            const std::vector<std::string> fields = split_fields(line, header.delimiter);
            if (fields.size() != header.fields.size())
                throw std::runtime_error("MID field count differs from MIF declaration");
            MifAttributes values;
            for (std::size_t index = 0; index < fields.size(); ++index)
            {
                if (header.fields[index].numeric)
                    values.numbers.push_back(mid_number(fields[index]));
                else
                    values.text.push_back(fields[index]);
            }
            rows.push_back(std::move(values));
        }
        catch (const std::runtime_error &error)
        {
            throw std::runtime_error("MID row " + std::to_string(rows.size() + 1) +
                                     ": " + error.what());
        }
    }
    if (input.bad())
        throw std::runtime_error("Unable to read MapInfo attributes");
    return rows;
}
