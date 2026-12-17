/********************************************************************/
/*                                                                  */
/* v.to.db - load values from vector to database                    */
/*                                                                  */
/* Radim Blazek, Radim.Blazek@dhv.cz, 6/2000                        */
/*                                                                  */
/* This file is part of GRASS GIS. It is free software. You can     */
/* redistribute it and/or modify it under the terms of              */
/* the GNU General Public License as published by the Free Software */
/* Foundation; either version 2 of the License, or (at your option) */
/* any later version.                                               */
/*                                                                  */
/********************************************************************/

#include "measurement_database.h"
#include "measurement_output.h"
#include "measurements.h"

#include <cstdio>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "dbmi.h"

namespace
{
Option *option(const char *key, const char *description, bool required = false)
{
    Option *setting = G_define_option();
    setting->key = key;
    setting->type = TYPE_STRING;
    setting->description = description;
    setting->required = required ? YES : NO;
    return setting;
}

Measure measurement(std::string_view name)
{
    if (name == "cat")
        return Measure::category;
    if (name == "label")
        return Measure::label;
    if (name == "area")
        return Measure::area;
    if (name == "length")
        return Measure::length;
    if (name == "count")
        return Measure::count;
    if (name == "coor")
        return Measure::coordinates;
    throw std::invalid_argument("Unknown vector measure");
}

MeasureUnits measurement_units(const char *unit)
{
    const std::string_view name = unit ? unit : "meters";
    if (name == "f" || name == "feet")
        return MeasureUnits::feet;
    if (name == "mi" || name == "miles")
        return MeasureUnits::miles;
    if (name == "k" || name == "kilometers")
        return MeasureUnits::kilometers;
    if (name == "a" || name == "acres")
        return MeasureUnits::acres;
    if (name == "h" || name == "hectares")
        return MeasureUnits::hectares;
    if (name == "me" || name == "meters")
        return MeasureUnits::meters;
    throw std::invalid_argument("Unknown vector measurement units");
}

int selected_types(char **answers)
{
    int types = 0;
    for (char **selected = answers; selected && *selected; ++selected)
    {
        const std::string_view name = *selected;
        if (name == "area")
            types |= AREA;
        else if (name == "line")
            types |= LINE;
        else if (name == "site")
            types |= DOT;
    }
    if (!types)
        throw std::invalid_argument("Specify a vector feature type");
    return types;
}

std::vector<VectorMeasurement> read_measurements(char *name, int types, Measure kind,
                                                 MeasureUnits units)
{
    char search_mapsets[] = "";
    char *mapset = G_find_vector(name, search_mapsets);
    if (!mapset)
        throw std::runtime_error("Unable to find the input vector");

    Map_info vector{};
    const int level = Vect_open_old(&vector, name, mapset);
    if (level != 2)
    {
        if (level > 0)
            Vect_close(&vector);
        throw std::runtime_error("Build vector topology with v.support before measuring");
    }
    std::unique_ptr<Map_info, decltype(&Vect_close)> opened(&vector, Vect_close);

    // Only the label operation needs the category text file.
    Categories categories{};
    const bool uses_labels = kind == Measure::label;
    if (uses_labels && G_read_vector_cats(name, mapset, &categories) < 0)
        throw std::runtime_error("Unable to read the vector category labels");
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(
        uses_labels ? &categories : nullptr, G_free_cats);

    std::vector<VectorMeasurement> rows = measure_vector(vector, types, kind, units, labels.get());
    if (Vect_close(opened.release()) != 0)
        throw std::runtime_error("Unable to close the input vector");
    return rows;
}

void print_sql(const MeasurementSql &sql, const std::vector<VectorMeasurement> &rows)
{
    for (const VectorMeasurement &row : rows)
    {
        if (const std::optional<std::string> statement = sql.write(row))
            std::cout << *statement << '\n';
        else
            G_warning("Category %d has more than one point. No coordinate statement was generated.",
                      row.category);
    }
    if (!std::cout.flush())
        throw std::runtime_error("Unable to write vector SQL statements");
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Report or load vector measurements by category.";

    Option *map = option("map", "Vector map to measure", true);
    map->gisprompt = "old,dig,vector";
    Option *type = option("type", "Vector feature types", true);
    type->multiple = YES;
    type->options = "area,line,site";
    Option *measurement_option = option("option", "Measurement to report or load", true);
    measurement_option->options = "cat,label,area,length,count,coor";
    Option *units = option("units", "Units for measurements");
    units->options = "mi,miles,f,feet,me,meters,k,kilometers,a,acres,h,hectares";
    Option *table = option("table", "Destination database table");
    Option *key = option("key", "Category key column");
    Option *first_column = option("col1", "Destination value column");
    Option *second_column = option("col2", "Destination northing column for coor");

    Flag *report = G_define_flag();
    report->key = 'p';
    report->description = "Print the measured values";
    Flag *sql_only = G_define_flag();
    sql_only->key = 's';
    sql_only->description = "Print SQL statements without connecting to the database";

    if (G_parser(argc, argv))
        return 1;
    try
    {
        const Measure kind = measurement(measurement_option->answer);
        const std::vector<VectorMeasurement> rows =
            read_measurements(map->answer, selected_types(type->answers), kind,
                              measurement_units(units->answer));
        if (report->answer)
        {
            write_measurement_report(std::cout, kind, rows);
            return std::cout.flush() ? 0 : 1;
        }

        dbConnection connection{};
        db_get_connection(&connection);
        const char *default_key = connection.keycol && *connection.keycol ? connection.keycol : "cat";
        MeasurementColumns columns{table->answer ? table->answer : "",
                                   key->answer ? key->answer : default_key,
                                   first_column->answer ? first_column->answer : "",
                                   second_column->answer ? second_column->answer : ""};
        const MeasurementSql query(kind, std::move(columns));
        if (sql_only->answer)
        {
            print_sql(query, rows);
            return 0;
        }

        const MeasurementUpdate result = update_database_measurements(query, rows);
        std::fprintf(stderr, "%zu categories read\n", rows.size());
        std::fprintf(stderr, "%zu records selected from the table\n", result.selected);
        std::fprintf(stderr, "%zu categories matched, %zu missing, %zu with multiple coordinates\n",
                     result.existing, result.missing, result.duplicate_coordinates);
        std::fprintf(stderr, "%zu records updated or inserted, %zu SQL errors\n",
                     result.updated, result.errors);
        return result.errors ? 1 : 0;
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}
