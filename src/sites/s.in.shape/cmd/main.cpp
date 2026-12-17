/******************************************************************************
 * main.c <s.in.shape>
 * import shapefile points file to GRASS sites file

 * @Copyright David D.Gray <ddgray@armadce.demon.co.uk>`
 * 12th. Apr. 2000
 * Last updated 31st. May. 2000
 *

 * This file is part of GRASS GIS. It is free software. You can
 * redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option)
 * any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 ******************************************************************************/

#include "site_dbf.h"
#include "site_file.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
bool has_height(int type)
{
    return type == SHPT_POINTZ || type == SHPT_MULTIPOINTZ;
}

bool has_measure(int type)
{
    return has_height(type) || type == SHPT_POINTM || type == SHPT_MULTIPOINTM;
}

bool has_points(int type)
{
    return type == SHPT_POINT || type == SHPT_MULTIPOINT || has_measure(type);
}

void set_category(ImportedSite &site, const SiteDbf &attributes, int record, CELL point,
                  std::optional<std::size_t> category)
{
    if (!category)
    {
        site.category = point;
        return;
    }

    const double value = attributes.number(record, *category).value_or(point);
    if (attributes.fields()[*category].type == FTDouble)
    {
        if (std::abs(value) > std::numeric_limits<FCELL>::max())
            throw std::runtime_error("The selected DBF category is outside the site category range");
        site.category = static_cast<FCELL>(value);
    }
    else
    {
        if (value < std::numeric_limits<CELL>::min() || value > std::numeric_limits<CELL>::max())
            throw std::runtime_error("The selected DBF category is outside the integer range");
        site.category = static_cast<CELL>(value);
    }
}

void import_shapes(SHPHandle shape, const SiteDbf &attributes, std::string name,
                   std::optional<std::size_t> category, bool height, double fixed_height, bool measure)
{
    int records = 0;
    int type = SHPT_NULL;
    SHPGetInfo(shape, &records, &type, nullptr, nullptr);
    if (!has_points(type))
        throw std::invalid_argument("The Shapefile must contain points or multipoints");
    if (records != attributes.records())
        throw std::runtime_error("The Shapefile and DBF record counts differ");

    SiteFile output(std::move(name));
    DateTime now{};
    TimeStamp timestamp{};
    datetime_get_local_time(&now);
    G_set_timestamp(&timestamp, &now);
    output.write_header("Imported from points Shapefile " + output.name() + ".shp.",
                        &timestamp);

    const bool use_z = has_height(type);
    const bool use_m = measure && has_measure(type);
    CELL sequence = 0;
    for (int record = 0; record < records; ++record)
    {
        if (attributes.deleted(record))
            continue;
        const std::unique_ptr<SHPObject, decltype(&SHPDestroyObject)> geometry(
            SHPReadObject(shape, record), SHPDestroyObject);
        if (!geometry)
            throw std::runtime_error("Unable to read a Shapefile record");
        if (geometry->nSHPType == SHPT_NULL)
            continue;
        if (geometry->nSHPType != type)
            throw std::runtime_error("Unexpected geometry type in the Shapefile");

        for (int vertex = 0; vertex < geometry->nVertices; ++vertex)
        {
            if (sequence == std::numeric_limits<CELL>::max())
                throw std::runtime_error("Too many Shapefile points for a site list");

            ImportedSite site{};
            site.east = geometry->padfX[vertex];
            site.north = geometry->padfY[vertex];
            if (height)
                site.height = use_z ? geometry->padfZ[vertex] : fixed_height;
            set_category(site, attributes, record, ++sequence, category);

            // Store the source shape record before its measure and fields.
            site.numbers.push_back(record + 1.0);
            if (use_m)
            {
                const double m = geometry->bMeasureIsUsed && geometry->padfM ?
                                 geometry->padfM[vertex] : 0;
                site.numbers.push_back(m < -1e38 ? 0 : m);
            }
            for (std::size_t field = 0; field < attributes.fields().size(); ++field)
            {
                if (attributes.fields()[field].numeric())
                    site.numbers.push_back(attributes.number(record, field).value_or(0));
                else
                    site.text.push_back(attributes.text(record, field).value_or(""));
            }
            output.write(site);
        }
    }
    output.publish();
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Import Shapefile points or multipoints into a site list.";

    Option *input = G_define_option();
    input->key = "in";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input point or multipoint Shapefile";

    Option *category = G_define_option();
    category->key = "attribute";
    category->type = TYPE_STRING;
    category->description = "Numeric DBF field to use as the site category";

    Option *height = G_define_option();
    height->key = "height";
    height->type = TYPE_DOUBLE;
    height->description = "Fixed height for points without a Z coordinate";

    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List DBF field names, types, and widths";

    Flag *z = G_define_flag();
    z->key = 'z';
    z->description = "Include a height coordinate";

    Flag *m = G_define_flag();
    m->key = 'm';
    m->description = "Include measures when the Shapefile defines them";

    if (G_parser(argc, argv))
        return 1;

    try
    {
        const std::string name = std::filesystem::path(input->answer).stem().string();
        const SiteDbf attributes(input->answer);
        if (list->answer)
        {
            std::cout << "Attributes available in " << name << '\n';
            attributes.list_fields(std::cout);
            return std::cout.flush() ? 0 : 1;
        }

        const std::unique_ptr<SHPInfo, decltype(&SHPClose)> shape(
            SHPOpen(input->answer, "rb"), SHPClose);
        if (!shape)
            throw std::runtime_error("Unable to open the Shapefile geometry");

        std::optional<std::size_t> category_field;
        if (category->answer && *category->answer)
        {
            category_field = attributes.find_field(category->answer);
            if (!category_field || !attributes.fields()[*category_field].numeric())
            {
                G_warning("No numeric DBF field <%s>. Using sequential site categories.",
                          category->answer);
                category_field.reset();
            }
        }

        const double fallback_height = height->answer ? std::atof(height->answer) : 0;
        if (z->answer && !std::isfinite(fallback_height))
            throw std::invalid_argument("The fixed site height must be finite");

        import_shapes(shape.get(), attributes, name, category_field, z->answer,
                      fallback_height, m->answer);
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
