#ifndef GRASS_CENSUS_RECORD_H
#define GRASS_CENSUS_RECORD_H

#include <cstddef>
#include <istream>
#include <optional>
#include <string>
#include <string_view>

enum class CensusFormat { fixed_width, stf1, pl94 };

struct CensusField
{
    std::size_t column;
    std::size_t width;
};

CensusField census_field(CensusFormat format, std::string_view name);

struct CensusRecord
{
    std::string first;
    std::string second;

    std::string_view field(CensusField definition) const;
    std::string number(CensusField definition) const;
    long integer(CensusField definition) const;
};

class CensusReader
{
public:
    explicit CensusReader(std::istream &input);
    CensusFormat format() const { return format_; }
    std::optional<CensusRecord> read();

private:
    std::istream &input_;
    CensusFormat format_ = CensusFormat::fixed_width;
};

#endif
