/*
* $Id$
*
****************************************************************************
*
* MODULE:   s.in.dbf - module to import DBF-tables as sites file
* AUTHOR(S): Markus Neteler  neteler@geog.uni-hannover.de
*            DBF-routines: Frank Warmerdam
*            Import concept: Alex Shevlakov (pg.in.dbf)
*            -l flag: David Gray (v.in.shape)
*            date parm, cleanup: Markus Neteler (1/2002)
* PURPOSE:  module to import DBF-tables as sites list
* COPYRIGHT:    (C) 2001 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/

#include "site_dbf.h"
#include "site_file.h"

#include <cstdio>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
std::string describe_fields(const SiteDbf &table, std::size_t dimensions)
{
    std::string description;
    const std::vector<SiteDbfField> &fields = table.fields();
    for (std::size_t index = 0; index < dimensions; ++index)
    {
        if (!description.empty())
            description += ' ';
        description += fields[index].name;
    }

    // Site lists store numeric attributes before text attributes.
    std::size_t ordinal = 0;
    for (bool numeric : {true, false})
    {
        for (std::size_t index = dimensions; index < fields.size(); ++index)
        {
            if (fields[index].numeric() == numeric)
                description += " " + std::to_string(++ordinal) + ':' + fields[index].name;
        }
    }
    return description;
}

double coordinate(const SiteDbf &table, int row, std::size_t column)
{
    const std::optional<double> value = table.number(row, column);
    if (!value)
        throw std::runtime_error("Missing coordinate in DBF row " + std::to_string(row + 1));
    return *value;
}

void import_sites(const SiteDbf &table, std::string name, bool third, TimeStamp *timestamp)
{
    const std::size_t dimensions = third ? 3 : 2;
    if (table.fields().size() < dimensions)
        throw std::runtime_error("The DBF table has too few coordinate fields");

    // Coordinates are read from the first columns in DBF order.
    for (std::size_t column = 0; column < dimensions; ++column)
        if (!table.fields()[column].numeric())
            throw std::runtime_error("The first DBF columns must contain numeric coordinates");

    SiteFile output(std::move(name));
    output.write_header(describe_fields(table, dimensions), timestamp);
    for (int row = 0; row < table.records(); ++row)
    {
        if (table.deleted(row))
            continue;
        ImportedSite site{};
        site.east = coordinate(table, row, 0);
        site.north = coordinate(table, row, 1);
        if (third)
            site.height = coordinate(table, row, 2);
        for (std::size_t field = dimensions; field < table.fields().size(); ++field)
        {
            if (table.fields()[field].numeric())
                site.numbers.push_back(table.number(row, field).value_or(0));
            else
                site.text.push_back(table.text(row, field).value_or(""));
        }
        output.write(site);
    }
    output.publish();
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Import a DBF table of coordinates into a GRASS site list.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input DBF file";

    Option *output = G_define_option();
    output->key = "sites";
    output->type = TYPE_STRING;
    output->gisprompt = "new,site_lists,sites";
    output->description = "Output site list";

    Option *date = G_define_option();
    date->key = "date";
    date->type = TYPE_STRING;
    date->key_desc = "timestamp";
    date->description = "Timestamp or timestamp range";

    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List DBF field names, types, and widths";

    Flag *third = G_define_flag();
    third->key = 'z';
    third->description = "Use the third column as a height coordinate";

    if (G_parser(argc, argv))
        return 1;

    try
    {
        const SiteDbf table(input->answer);
        if (list->answer)
        {
            std::cout << "Attribute fields available in " << input->answer << ":\n";
            table.list_fields(std::cout);
            return std::cout.flush() ? 0 : 1;
        }

        TimeStamp timestamp{};
        if (date->answer && G_scan_timestamp(&timestamp, date->answer) != 1)
            throw std::invalid_argument("Invalid site timestamp");
        const std::string name = output->answer ? output->answer :
                                 std::filesystem::path(input->answer).stem().string();
        import_sites(table, name, third->answer, date->answer ? &timestamp : nullptr);
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
