#include "census_record.h"

#include <algorithm>
#include <charconv>
#include <iterator>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace
{
#include "id_section.h"
#include "matrix.h"
#include "pl94_matrix.h"

constexpr std::size_t second_part_offset = 4805;
constexpr CensusField record_number{19, 6};
constexpr CensusField part_number{25, 4};

std::optional<std::string> read_line(std::istream &input)
{
    std::string line;
    if (!std::getline(input, line))
    {
        if (!input.bad() && input.eof())
            return std::nullopt;
        throw std::runtime_error("Unable to read a Census record");
    }
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    return line;
}

template<typename Entry, std::size_t count>
std::optional<CensusField> matrix_field(const Entry (&entries)[count],
                                        std::string_view name)
{
    // The last table entry marks the end of the last data field.
    const Entry *last = std::end(entries) - 1;
    const Entry *found = std::find_if(std::begin(entries), last,
        [name](const Entry &entry) { return entry.field == name; });
    if (found == last)
        return std::nullopt;

    return CensusField{static_cast<std::size_t>(found->col),
                       static_cast<std::size_t>((found + 1)->col - found->col)};
}
}

CensusField census_field(CensusFormat format, std::string_view name)
{
    // A through Z encode widths of one through twenty-six characters.
    if (name.size() >= 2 && name.size() <= 5 && name[0] >= 'A' && name[0] <= 'Z')
    {
        std::size_t column = 0;
        const char *end = name.data() + name.size();
        const std::from_chars_result parsed =
            std::from_chars(name.data() + 1, end, column);
        if (parsed.ec == std::errc() && parsed.ptr == end && column > 0)
            return {column, static_cast<std::size_t>(name[0] - 'A' + 1)};
    }
    for (const ID_SEC &entry : id)
        if (entry.len > 0 && entry.name == name)
            return {static_cast<std::size_t>(entry.col),
                    static_cast<std::size_t>(entry.len)};

    std::optional<CensusField> definition;
    if (format == CensusFormat::stf1)
        definition = matrix_field(matrix, name);
    else if (format == CensusFormat::pl94)
        definition = matrix_field(pl94matrix, name);
    if (definition)
        return *definition;

    throw std::invalid_argument("Unknown Census field: " + std::string(name));
}

std::string_view CensusRecord::field(CensusField definition) const
{
    if (definition.column == 0 || definition.width == 0)
        throw std::invalid_argument("Census field has an invalid column or width");

    std::size_t offset = definition.column - 1;
    std::string_view part = first;
    if (!second.empty() && offset >= second_part_offset)
    {
        offset -= second_part_offset;
        part = second;
    }
    if (offset >= part.size() || definition.width > part.size() - offset)
        throw std::runtime_error("Census field extends beyond its record");
    return part.substr(offset, definition.width);
}

std::string CensusRecord::number(CensusField definition) const
{
    // Missing or restricted numeric data uses spaces in Census records.
    std::string value(field(definition));
    std::replace(value.begin(), value.end(), ' ', '0');
    return value;
}

long CensusRecord::integer(CensusField definition) const
{
    std::string_view value = field(definition);
    const std::size_t start = value.find_first_not_of(' ');
    if (start == std::string_view::npos)
        throw std::runtime_error("Missing integer in Census record");
    value.remove_prefix(start);
    value.remove_suffix(value.size() - value.find_last_not_of(' ') - 1);
    if (value.front() == '+')
        value.remove_prefix(1);

    long number = 0;
    const char *end = value.data() + value.size();
    const std::from_chars_result parsed = std::from_chars(value.data(), end, number);
    if (parsed.ec != std::errc() || parsed.ptr != end)
        throw std::runtime_error("Invalid integer in Census record");
    return number;
}

CensusReader::CensusReader(std::istream &input) : input_(input)
{
    const std::streampos start = input_.tellg();
    if (const std::optional<std::string> first = read_line(input_))
    {
        if (first->compare(0, 4, "STF1") == 0 && first->size() >= 4699)
            format_ = CensusFormat::stf1;
        else if (first->compare(0, 4, "PL94") == 0)
            format_ = CensusFormat::pl94;
    }
    input_.clear();
    if (!input_.seekg(start))
        throw std::runtime_error("Unable to rewind Census input");
}

std::optional<CensusRecord> CensusReader::read()
{
    std::optional<std::string> first = read_line(input_);
    if (!first)
        return std::nullopt;
    if (format_ != CensusFormat::stf1)
        return CensusRecord{std::move(*first), {}};

    std::optional<std::string> second = read_line(input_);
    if (!second || second->empty())
        throw std::runtime_error("Missing second part of a Census STF1 record");

    CensusRecord first_part{std::move(*first), {}};
    CensusRecord second_part{std::move(*second), {}};
    // Both lines identify the same logical record and consecutive parts.
    if (first_part.field({1, 13}) != second_part.field({1, 13}) ||
        first_part.field(record_number) != second_part.field(record_number) ||
        second_part.integer(part_number) - first_part.integer(part_number) != 1)
        throw std::runtime_error("The two parts of a Census STF1 record differ");

    return CensusRecord{std::move(first_part.first), std::move(second_part.first)};
}
