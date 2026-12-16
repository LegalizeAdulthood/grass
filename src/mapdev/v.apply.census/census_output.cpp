#include "census_output.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <utility>

#include "CC.h"
#include "gis.h"

namespace
{
std::string format_value(long double value)
{
    std::ostringstream formatted;
    formatted << std::setprecision(std::numeric_limits<long double>::digits10)
              << value;
    return formatted.str();
}

std::string site_category(long double value)
{
    if (std::abs(value) > std::numeric_limits<FCELL>::max())
        throw std::runtime_error("Census result exceeds the site category range");
    std::string text = format_value(value);
    const std::size_t exponent = text.find('e');

    // The site reader uses the decimal point to identify floating categories.
    if (text.find('.') == std::string::npos &&
        (exponent != std::string::npos ||
         value < std::numeric_limits<CELL>::min() ||
         value > std::numeric_limits<CELL>::max()))
        text.insert(exponent == std::string::npos ? text.size() : exponent, ".0");
    return text;
}
}

CensusOutputSpec census_output_spec(std::string_view choice, CensusFormat format)
{
    CensusOutputSpec spec{CensusOutputType::coordinates, {}};
    if (choice == "att" || choice == "atts")
        spec.type = CensusOutputType::attributes;
    else if (choice == "site" || choice == "sites")
        spec.type = CensusOutputType::sites;
    else if (choice.substr(0, 6) == "table:")
    {
        spec.type = CensusOutputType::table;
        choice.remove_prefix(6);
        do
        {
            const std::size_t separator = choice.find(':');
            CensusField field = census_field(format, choice.substr(0, separator));
            // The description field is 66 characters even when called Z192.
            if (field.column == 192 && field.width == 26)
                field.width = 66;
            spec.columns.push_back(field);

            if (separator == std::string_view::npos)
                break;
            choice.remove_prefix(separator + 1);
        }
        while (true);
    }
    else if (choice != "-")
        throw std::invalid_argument("Unknown Census output type: " + std::string(choice));

    if (format == CensusFormat::fixed_width && spec.type != CensusOutputType::table)
        spec.type = CensusOutputType::numbers;
    return spec;
}

void print_census_document(const char *name, std::ostream &output)
{
    const std::filesystem::path path =
        std::filesystem::path(G_gisbase()) / "etc" / "census.docs" / name;
    std::ifstream document(path, std::ios::binary);
    if (!document || !(output << document.rdbuf()))
        throw std::runtime_error("Unable to print Census documentation: " +
                                 std::string(name));
}

CensusOutput::CensusOutput(CensusOutputSpec spec, std::string name, int zone,
                           std::string spheroid)
    : spec_(std::move(spec)), zone_(zone)
{
    const bool has_coordinates = spec_.type != CensusOutputType::table &&
                                 spec_.type != CensusOutputType::numbers;
    if (has_coordinates && zone_ && CC_u2ll_spheroid(spheroid.data()) != 1)
        throw std::invalid_argument("Unknown spheroid for Census coordinates: " + spheroid);

    if (spec_.type != CensusOutputType::attributes &&
        spec_.type != CensusOutputType::sites)
        return;
    if (G_legal_filename(name.data()) < 0)
        throw std::invalid_argument("Invalid Census output map name: " + name);

    std::string element = spec_.type == CensusOutputType::attributes ? "dig_att" : "site_lists";
    G_make_mapset_element(element.data());
    destination_ = std::filesystem::path(G_location_path()) / G_mapset() / element / name;

    char *temporary = G_tempfile();
    temporary_ = temporary;
    G_free(temporary);
    file_.open(temporary_);
    if (!file_)
        throw std::runtime_error("Unable to open the temporary Census result");
}

CensusOutput::~CensusOutput()
{
    if (file_.is_open())
        file_.close();
    if (!temporary_.empty())
    {
        std::error_code error;
        std::filesystem::remove(temporary_, error);
    }
}

void CensusOutput::write(const CensusRecord &record, long double value)
{
    std::ostream &output = file_.is_open() ? static_cast<std::ostream &>(file_) : std::cout;
    if (spec_.type == CensusOutputType::table)
    {
        for (CensusField column : spec_.columns)
            output << record.field(column) << ':';
        output << ' ' << format_value(value) << '\n';
    }
    else if (spec_.type == CensusOutputType::numbers)
        output << format_value(value) << '\n';
    else
    {
        // Census label points are stored as signed degrees times one million.
        double east = record.integer({278, 10}) / 1000000.0;
        double north = record.integer({269, 9}) / 1000000.0;
        if (zone_)
        {
            int zone = zone_;
            // CC_ll2u expects arcseconds with west longitude positive.
            if (CC_ll2u(north * 3600.0, -east * 3600.0, &east, &north, &zone) != 1)
                throw std::runtime_error("Unable to project the Census label point");
        }

        std::ostringstream coordinates;
        coordinates << std::fixed << std::setprecision(zone_ ? 2 : 6);
        if (spec_.type == CensusOutputType::sites)
            coordinates << east << '|' << north << "|#" << site_category(value);
        else
        {
            if (spec_.type == CensusOutputType::attributes)
                coordinates << "A ";
            coordinates << east << ' ' << north << ' ';
            if (spec_.type == CensusOutputType::attributes)
            {
                const long double category = std::trunc(value);
                if (category < std::numeric_limits<CELL>::min() ||
                    category > std::numeric_limits<CELL>::max())
                    throw std::runtime_error("Census result exceeds the vector category range");
                coordinates << static_cast<CELL>(category);
            }
            else
                coordinates << format_value(value);
        }
        output << coordinates.str() << '\n';
    }
    if (!output)
        throw std::runtime_error("Unable to write a Census result");
}

void CensusOutput::finish()
{
    if (!file_.is_open())
    {
        if (!std::cout.flush())
            throw std::runtime_error("Unable to flush Census results");
        return;
    }

    file_.close();
    if (!file_)
        throw std::runtime_error("Unable to finish writing Census results");
    std::error_code error;
    std::filesystem::rename(temporary_, destination_, error);
    if (error)
        throw std::runtime_error("Unable to publish Census results: " + error.message());
    temporary_.clear();
}
