/*-
 * s.windavg - GRASS program to window averages of sites
 * Copyright (C) 1994. James Darrell McCauley.
 *
 * Author: James Darrell McCauley (mccauley@ecn.purdue.edu)
 *         USDA Fellow
 *         Department of Agricultural Engineering
 *         Purdue University
 *         West Lafayette, Indiana 47907-1146 USA
 *
 * Permission to use, copy, modify, and distribute this software and its
 * documentation for non-commercial purposes is hereby granted. This
 * software is provided "as is" without express or implied warranty.
 *
 * JAMES DARRELL MCCAULEY (JDM) MAKES NO EXPRESS OR IMPLIED WARRANTIES
 * (INCLUDING BY WAY OF EXAMPLE, MERCHANTABILITY) WITH RESPECT TO ANY
 * ITEM, AND SHALL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL
 * OR CONSEQUENTAL DAMAGES ARISING OUT OF THE POSSESSION OR USE OF
 * ANY SUCH ITEM. LICENSEE AND/OR USER AGREES TO INDEMNIFY AND HOLD
 * JDM HARMLESS FROM ANY CLAIMS ARISING OUT OF THE USE OR POSSESSION
 * OF SUCH ITEMS.
 *
 * Modification History:
 * <08 Jan 1994> - began coding (jdm)
 * <06 Jan 1994> - announced version 0.1B on pasture.ecn.purdue.edu (jdm)
 * <30 Oct 2000> - Updated for GRASS 5.0 (Eric G. Miller)
 */

#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "gis.h"
#include "site.h"
#include "site_file.h"

namespace
{
enum class Attribute { category, dimension, decimal, string };
struct Accumulator
{
    double sum = 0.0;
    std::uint64_t count = 0;
};
using Cells = std::unordered_map<std::int64_t, Accumulator>;

double selected_value(const Site &site, Attribute attribute, int index)
{
    switch (attribute)
    {
    case Attribute::dimension:
        return site.dim[index];
    case Attribute::decimal:
        return site.dbl_att[index];
    case Attribute::string:
    {
        char *end = nullptr;
        errno = 0;
        const double value = std::strtod(site.str_att[index], &end);
        if (end == site.str_att[index] || errno == ERANGE || !std::isfinite(value))
            throw std::runtime_error("Cannot convert sites string attribute to a number");
        return value;
    }
    case Attribute::category:
        switch (site.cattype)
        {
        case CELL_TYPE: return site.ccat;
        case FCELL_TYPE: return site.fcat;
        case DCELL_TYPE: return site.dcat;
        default: throw std::runtime_error("Sites list has no category values");
        }
    }
    throw std::runtime_error("Invalid attribute selection");
}

Cells accumulate(FILE *input, Cell_head &window, Attribute attribute, int index)
{
    int dims = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(input, &dims, &category, &strings, &numbers) != 0)
        throw std::runtime_error("Unable to determine the sites list format");
    if ((attribute == Attribute::dimension && (index < 2 || index >= dims)) ||
        (attribute == Attribute::decimal && (index < 0 || index >= numbers)) ||
        (attribute == Attribute::string && (index < 0 || index >= strings)))
        throw std::runtime_error("Sites attribute index out of range");
    if (attribute == Attribute::dimension)
        index -= 2;

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dims, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Unable to allocate a sites record");

    Cells cells;
    int status = 0;
    while ((status = G_site_get(input, site.get())) == 0)
    {
        if (!G_site_in_region(site.get(), &window))
            continue;
        // The averaging window includes its north and east edges.
        const int column = static_cast<int>(std::ceil(G_easting_to_col(site->east, &window))) - 1;
        const int row = static_cast<int>(G_northing_to_row(site->north, &window));
        if (column < 0 || column >= window.cols || row < 0 || row >= window.rows)
            continue;
        const std::int64_t key = static_cast<std::int64_t>(column) * window.rows + row;
        Accumulator &cell = cells[key];
        cell.sum += selected_value(*site, attribute, index);
        ++cell.count;
    }
    if (status != EOF || ferror(input))
        throw std::runtime_error("Cannot read input sites record");
    return cells;
}

void write_averages(FILE *output, const Cells &cells, Cell_head &window, bool gnuplot,
                    bool suppress_empty, bool verbose)
{
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(CELL_TYPE, 2, 0, 1), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Unable to allocate an output site");

    for (int column = 0; column < window.cols; ++column)
    {
        site->east = G_col_to_easting(column + 0.5, &window);
        for (int row = 0; row < window.rows; ++row)
        {
            const std::int64_t key = static_cast<std::int64_t>(column) * window.rows + row;
            const Cells::const_iterator found = cells.find(key);
            if (found == cells.end() && suppress_empty && !gnuplot)
                continue;

            site->north = G_row_to_northing(row + 0.5, &window);
            const double mean = found == cells.end() ? 0.0 :
                found->second.sum / static_cast<double>(found->second.count);
            if (gnuplot)
                fprintf(output, "%g %g %g\n", site->east, site->north, mean);
            else
            {
                if (key >= std::numeric_limits<CELL>::max())
                    throw std::runtime_error("Region has too many cells for sites categories");
                site->ccat = static_cast<CELL>(key + 1);
                site->dbl_att[0] = mean;
                G_site_put(output, site.get());
            }
        }
        if (gnuplot)
            fputc('\n', output);
        if (verbose)
            G_percent(column + 1, window.cols, 1);
        if (ferror(output))
            throw std::runtime_error("Cannot write site averages");
    }
}

Attribute input_attribute(const char *type)
{
    if (std::strcmp(type, "dim") == 0)
        return Attribute::dimension;
    if (std::strcmp(type, "decimal") == 0)
        return Attribute::decimal;
    if (std::strcmp(type, "string") == 0)
        return Attribute::string;
    return Attribute::category;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Average a site attribute within each cell of the region.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites list";
    input->gisprompt = "old,site_lists,sites";

    Option *attr = G_define_option();
    attr->key = "attr";
    attr->type = TYPE_STRING;
    attr->description = "Attribute to average";
    attr->options = "dim,cat,decimal,string";
    attr->answer = "cat";

    Option *index = G_define_option();
    index->key = "index";
    index->type = TYPE_INTEGER;
    index->description = "Attribute index (ignored for cat)";
    index->answer = "1";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Output sites list";
    output->gisprompt = "new,site_lists,sites";

    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet";

    Flag *no_empty = G_define_flag();
    no_empty->key = 'z';
    no_empty->description = "Suppress cells without sites";

    Flag *gnuplot = G_define_flag();
    gnuplot->key = 'p';
    gnuplot->description = "Write g.gnuplot data to standard output";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        char *mapset = G_find_file2("site_lists", input->answer, "");
        if (!mapset)
            throw std::runtime_error("Input sites list not found");
        const std::unique_ptr<FILE, decltype(&fclose)> source(
            G_sites_open_old(input->answer, mapset), fclose);
        if (!source)
            throw std::runtime_error("Cannot open input sites list");

        Cell_head window{};
        G_get_window(&window);
        const Attribute selected = input_attribute(attr->answer);
        const int field = std::atoi(index->answer);
        if (selected != Attribute::category && field < 1)
            throw std::runtime_error("Attribute index must be positive");
        const Cells cells = accumulate(source.get(), window, selected,
                                       selected == Attribute::category ? 0 : field - 1);
        if (!output->answer || gnuplot->answer)
        {
            write_averages(stdout, cells, window, gnuplot->answer != 0,
                           no_empty->answer != 0, quiet->answer == 0);
            if (fflush(stdout) == EOF)
                throw std::runtime_error("Cannot flush site averages");
        }
        else
        {
            if (G_find_file("site_lists", output->answer, G_mapset()))
                throw std::runtime_error("Output sites list already exists");

            SiteFile destination(output->answer);
            destination.write_header(std::string("moving average of ") + input->answer, nullptr);
            write_averages(destination.stream(), cells, window, false,
                           no_empty->answer != 0, quiet->answer == 0);
            destination.publish();
        }
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
