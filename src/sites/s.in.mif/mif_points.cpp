#include "mif_points.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace
{
namespace fs = std::filesystem;

std::string lower(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

std::string_view trim(std::string_view value)
{
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos)
        return {};
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

fs::path companion(const fs::path &base, const char *lowercase, const char *uppercase)
{
    fs::path path = base;
    path += lowercase;
    if (fs::exists(path))
        return path;

    fs::path alternative = base;
    alternative += uppercase;
    return fs::exists(alternative) ? alternative : path;
}

bool numeric_field(const std::string &type)
{
    const std::string name = lower(type.substr(0, type.find_first_of("( \t")));
    return name == "integer" || name == "smallint" || name == "largeint" ||
           name == "decimal" || name == "float";
}

MifField read_field(const std::string &text)
{
    MifField field{};
    std::istringstream row(text);
    if (!(row >> std::quoted(field.name)) || field.name.empty() ||
        !std::getline(row >> std::ws, field.type) || trim(field.type).empty())
        throw std::runtime_error("Invalid MapInfo field declaration");
    field.type = std::string(trim(field.type));
    field.numeric = numeric_field(field.type);
    return field;
}
}

MifPaths mif_paths(const fs::path &input)
{
    const std::string extension = lower(input.extension().string());
    fs::path base = input;
    if (extension == ".mif" || extension == ".mid")
        base.replace_extension();

    return {extension == ".mif" ? input : companion(base, ".mif", ".MIF"),
            extension == ".mid" ? input : companion(base, ".mid", ".MID"),
            base.filename().string()};
}

MifHeader read_mif_header(std::istream &input)
{
    MifHeader header;
    std::string line;
    while (std::getline(input, line))
    {
        // The first line may start with a UTF-8 byte order mark.
        if (line.compare(0, 3, "\xef\xbb\xbf") == 0)
            line.erase(0, 3);
        std::istringstream words(line);
        std::string keyword;
        if (!(words >> keyword))
            continue;
        keyword = lower(std::move(keyword));
        if (keyword == "data")
            return header;

        std::string argument;
        std::getline(words >> std::ws, argument);
        const std::string_view value = trim(argument);
        if (keyword == "version")
            header.version = value;
        else if (keyword == "charset")
            header.charset = value;
        else if (keyword == "coordsys")
            header.coordinates = value;
        else if (keyword == "delimiter")
        {
            if (value.size() != 3 || value.front() != '"' || value.back() != '"' ||
                value[1] == '"')
                throw std::runtime_error("Invalid MapInfo field delimiter");
            header.delimiter = value[1];
        }
        else if (keyword == "columns")
        {
            int count = 0;
            std::istringstream count_stream{std::string(value)};
            if (!(count_stream >> count) || count < 0)
                throw std::runtime_error("Invalid MapInfo field count");
            header.fields.clear();
            for (int index = 0; index < count; ++index)
            {
                if (!std::getline(input, line))
                    throw std::runtime_error("Truncated MapInfo field declarations");
                header.fields.push_back(read_field(line));
            }
        }
    }
    throw std::runtime_error("MapInfo file has no Data section");
}

std::vector<MifPoint> read_mif_points(std::istream &input)
{
    std::vector<MifPoint> points;
    std::string line;
    while (std::getline(input, line))
    {
        std::istringstream words(line);
        words.imbue(std::locale::classic());
        std::string keyword;
        if (!(words >> keyword))
            continue;
        keyword = lower(std::move(keyword));
        if (keyword == "point")
        {
            MifPoint point{};
            if (!(words >> point.east >> point.north) ||
                !std::isfinite(point.east) || !std::isfinite(point.north))
                throw std::runtime_error("Invalid MapInfo point coordinates");
            points.push_back(point);
        }
        // Point styles such as Symbol and Font do not consume MID rows.
        else if (keyword != "symbol" && keyword != "font" && keyword != "style")
            throw std::runtime_error("MapInfo site import requires Point geometry");
    }
    if (input.bad())
        throw std::runtime_error("Unable to read MapInfo point geometry");
    return points;
}
