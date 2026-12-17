/******************************************************************************
 * main.cpp [s.in.mif]
 * Import MapInfo MIF/MID pair

 * @Copyright David D.Gray <ddgray@armadce.demon.co.uk>
 * 10th. Aug. 2000
 * Last updated 11th. Oct. 2000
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

#include "mif_attributes.h"
#include "site_file.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <stdexcept>

namespace
{
void write_details(std::ostream &output, const MifHeader &header)
{
    output << "MapInfo Data File:\n"
           << "Version: " << header.version << '\n'
           << "Charset: " << header.charset << '\n'
           << "Delimiter: " << header.delimiter << '\n'
           << "Projection info: " << header.coordinates << '\n'
           << "Field data -- " << header.fields.size() << " columns\n";
    for (std::size_t index = 0; index < header.fields.size(); ++index)
    {
        const MifField &field = header.fields[index];
        output << "Field " << index << " is " << field.name
               << " of type " << field.type << '\n';
    }
}

void write_log(const std::filesystem::path &path, const MifPaths &inputs,
               const MifHeader &header, const std::vector<MifPoint> &points,
               const std::vector<MifAttributes> &attributes)
{
    if (std::filesystem::exists(path) &&
        (std::filesystem::equivalent(path, inputs.geometry) ||
         (std::filesystem::exists(inputs.attributes) &&
          std::filesystem::equivalent(path, inputs.attributes))))
        throw std::runtime_error("MapInfo log path refers to an input file");

    std::ofstream log(path);
    if (!log)
        throw std::runtime_error("Cannot open MapInfo log " + path.string());
    log.imbue(std::locale::classic());
    log << std::setprecision(std::numeric_limits<double>::max_digits10);
    write_details(log, header);
    for (std::size_t index = 0; index < points.size(); ++index)
    {
        log << "\nSite " << index << "\nX: " << points[index].east
            << "\nY: " << points[index].north << '\n';
        if (!attributes.empty())
        {
            for (double value : attributes[index].numbers)
                log << "NUMERIC: " << value << '\n';
            for (const std::string &value : attributes[index].text)
                log << "STRING: " << value << '\n';
        }
    }
    log.close();
    if (!log)
        throw std::runtime_error("Cannot write MapInfo log " + path.string());
}

int import_sites(const MifPaths &paths, const char *name, const char *log,
                 bool list)
{
    std::ifstream geometry(paths.geometry, std::ios::binary);
    if (!geometry)
        throw std::runtime_error("Cannot open MapInfo input " + paths.geometry.string());
    const MifHeader header = read_mif_header(geometry);
    if (list)
    {
        write_details(std::cout, header);
        return EXIT_SUCCESS;
    }

    const std::vector<MifPoint> points = read_mif_points(geometry);
    if (points.size() > static_cast<std::size_t>(std::numeric_limits<CELL>::max()))
        throw std::runtime_error("Too many MapInfo sites for integer categories");

    std::vector<MifAttributes> attributes;
    if (std::filesystem::exists(paths.attributes))
    {
        std::ifstream source(paths.attributes, std::ios::binary);
        if (!source)
            throw std::runtime_error("Cannot open MapInfo input " + paths.attributes.string());
        attributes = read_mid_attributes(source, header);
        if (attributes.size() != points.size())
            throw std::runtime_error("MapInfo point and MID record counts differ");
    }
    else
        G_warning("No MID file at %s. Importing point geometry.", paths.attributes.string().c_str());

    SiteFile output(name && *name ? name : paths.name);
    output.write_header("MapInfo points from " + paths.geometry.filename().string(), nullptr);
    for (std::size_t index = 0; index < points.size(); ++index)
    {
        const MifPoint &point = points[index];
        ImportedSite site{point.east, point.north, std::nullopt,
                          static_cast<CELL>(index), {}, {}};
        if (!attributes.empty())
        {
            site.numbers = attributes[index].numbers;
            site.text = attributes[index].text;
        }
        output.write(site);
    }
    if (log && *log)
        write_log(log, paths, header, points, attributes);
    output.publish();
    return EXIT_SUCCESS;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Import MapInfo point data into a GRASS sites list.";

    Option *input = G_define_option();
    input->key = "in";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "MapInfo MIF or MID file";

    Option *output = G_define_option();
    output->key = "out";
    output->type = TYPE_STRING;
    output->description = "Output sites list name";

    Option *log = G_define_option();
    log->key = "logfile";
    log->type = TYPE_STRING;
    log->answer = "mif.log";
    log->description = "Log file name";

    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List field declarations and exit";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        return import_sites(mif_paths(input->answer), output->answer,
                            log->answer, list->answer != 0);
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
