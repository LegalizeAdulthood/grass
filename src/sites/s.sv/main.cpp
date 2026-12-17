/*-s.sv
** Copyright (c) 1994, 1995. James Darrell McCauley
** Author: James Darrell McCauley
**
** Permission to use, copy, modify, and distribute this software and its
** documentation for any purpose and without fee is hereby granted. This
** software is provided "as is" without express or implied warranty.
**
** Modification History:
** 0.1B <15 Oct 1994> pieced together first version from s.semivar (jdm)
** 0.2B <24 Oct 1994> enabled reading from stdin (jdm)
** 0.3B <02 Jan 1995> cleaned Gmakefile, man page, added html (jdm)
** 0.4B <25 Feb 1995> cleaned 'gcc -Wall' warnings (jdm)
** 0.5B <13 Apr 1995> added POINTSSTYLE & LINESTYLE to sv.h (jdm)
** 0.6B <25 Jun 1995> new sites API (jdm)
**
**/

/* "s.sv v 0.6B <25 Jun 1995>; Copyright (c) 1994-1995. James Darrell McCauley */

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <limits>
#include <locale>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "gis.h"
#include "readsites.h"
#include "site_plot.h"

namespace
{
constexpr double degrees = 180.0 / 3.14159265358979323846;
struct Lag
{
    double sum_squares = 0.0;
    std::uint64_t pairs = 0;
};

FILE *open_sites(char *name)
{
    if (name)
    {
        char *mapset = G_find_file2("site_lists", name, "");
        if (!mapset)
            throw std::runtime_error("Input sites list not found");
        FILE *file = G_fopen_sites_old(name, mapset);
        if (!file)
            throw std::runtime_error("Cannot open input sites list");
        return file;
    }

    // The sites format reader rewinds its input after inspecting the layout.
    std::unique_ptr<FILE, decltype(&fclose)> file(tmpfile(), fclose);
    if (!file)
        throw std::runtime_error("Cannot open a temporary file for standard input");
    char buffer[4096];
    for (std::size_t count; (count = fread(buffer, 1, sizeof(buffer), stdin)) != 0;)
        if (fwrite(buffer, 1, count, file.get()) != count)
            throw std::runtime_error("Cannot copy standard input to a temporary file");
    if (ferror(stdin) || fflush(file.get()) == EOF)
        throw std::runtime_error("Cannot read standard input");
    rewind(file.get());
    return file.release();
}

std::vector<Lag> semivariance(const Z *sample, int count, const Cell_head &region,
                              double lag, double tolerance, const Option &direction,
                              double angle_tolerance, bool verbose)
{
    const double max_lag = std::ceil(std::hypot(region.east - region.west,
                                                region.north - region.south) / lag);
    if (!(max_lag >= 1) || max_lag >= std::numeric_limits<int>::max())
        throw std::runtime_error("Lag is too small for the current region");
    std::vector<Lag> bins(static_cast<std::size_t>(max_lag));
    const bool directional = direction.answer != nullptr;
    const double angle = directional ? std::strtod(direction.answer, nullptr) : 0.0;
    if (!std::isfinite(angle))
        throw std::runtime_error("Direction must be finite");

    bool skipped = false;
    for (int first = 0; first < count; ++first)
    {
        for (int second = 0; second < count; ++second)
        {
            if (first == second)
                continue;
            /* Calculate separation and angle clockwise from north. */
            const double east = sample[first].x - sample[second].x;
            const double north = sample[first].y - sample[second].y;
            const double angle_to_site = std::atan2(east, north) * degrees;
            if (directional && std::abs(std::remainder(angle_to_site - angle, 360.0)) > angle_tolerance)
                continue;

            /* Find the positive lag bin whose tolerance contains the separation. */
            const double distance = std::hypot(east, north);
            const double bin = std::ceil(distance / lag - 0.5);
            if (bin < 1 || bin > max_lag || std::abs(distance - bin * lag) > tolerance)
            {
                skipped = true;
                continue;
            }
            Lag &bucket = bins[static_cast<std::size_t>(bin) - 1];
            const double difference = sample[first].z - sample[second].z;
            bucket.sum_squares += difference * difference;
            ++bucket.pairs;
        }
        if (verbose)
            G_percent(first + 1, count, 5);
    }
    if (skipped)
        G_warning("Some site pairs were outside the lag tolerance");
    return bins;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Estimate a sample semivariogram from a sites list.";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->description = "Input sites list (default: standard input)";
    input->gisprompt = "old,site_lists,sites,input";

    Option *lag = G_define_option();
    lag->key = "lag";
    lag->type = TYPE_DOUBLE;
    lag->required = YES;
    lag->description = "Nominal lag distance";

    Option *lagtol = G_define_option();
    lagtol->key = "lagtol";
    lagtol->type = TYPE_DOUBLE;
    lagtol->description = "Lag tolerance";

    Option *direction = G_define_option();
    direction->key = "direction";
    direction->type = TYPE_DOUBLE;
    direction->description = "Direction clockwise from north";

    Option *angtol = G_define_option();
    angtol->key = "angtol";
    angtol->type = TYPE_DOUBLE;
    angtol->description = "Direction tolerance";

    Option *graph = G_define_option();
    graph->key = "graph";
    graph->type = TYPE_STRING;
    graph->description = "Base name of the saved plot files";

    Option *field = G_define_option();
    field->key = "field";
    field->type = TYPE_INTEGER;
    field->description = "Decimal attribute to use";
    field->answer = "1";

    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet";

    Flag *plot = G_define_flag();
    plot->key = 'p';
    plot->description = "Plot the sample semivariogram";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        const double lag_distance = std::strtod(lag->answer, nullptr);
        const double tolerance = lagtol->answer ? std::strtod(lagtol->answer, nullptr) :
                                                  lag_distance * 0.5;
        const double angular = angtol->answer ? std::strtod(angtol->answer, nullptr) : 0.0;
        const int attribute = std::atoi(field->answer);
        if (!std::isfinite(lag_distance) || lag_distance <= 0 ||
            !std::isfinite(tolerance) || tolerance < 0 || tolerance > lag_distance * 0.5)
            throw std::runtime_error("Lag must be positive and its tolerance within half the lag");
        if (!std::isfinite(angular) || angular < 0)
            throw std::runtime_error("Direction tolerance must be finite and nonnegative");
        if (attribute < 1)
            throw std::runtime_error("Decimal attribute must have a positive index");

        if (G_begin_distance_calculations() > 1)
            G_warning("Semivariogram distances use the current coordinate units");
        Cell_head region{};
        G_get_window(&region);
        Z *raw_sites = nullptr;
        const int count = G_readsites(open_sites(input->answer), 0, quiet->answer == 0,
                                      attribute, &region, &raw_sites);
        const std::unique_ptr<Z, decltype(&G_free)> sites(raw_sites, G_free);
        if (count <= 0)
            throw std::runtime_error("No sites found in the current region");

        const std::vector<Lag> bins = semivariance(sites.get(), count, region, lag_distance,
                                                   tolerance, *direction, angular, quiet->answer == 0);
        std::ostringstream data;
        data.imbue(std::locale::classic());
        for (std::size_t index = 0; index < bins.size(); ++index)
            if (bins[index].sum_squares > 0)
                data << (index + 1) * lag_distance << ' '
                     << bins[index].sum_squares / (2.0 * bins[index].pairs) << ' '
                     << bins[index].pairs << '\n';

        if (plot->answer || graph->answer)
            output_site_plot(graph->answer, "#h g N(n)\n" + data.str(),
                             "set size 1,0.9\nset title 'Sample Semivariogram'\n"
                             "set nokey\nset xlabel 'lag (h)'\n"
                             "plot sites_data using 1:2 title '' with points\n");
        else if (fputs(data.str().c_str(), stdout) == EOF || fflush(stdout) == EOF)
            throw std::runtime_error("Cannot write sample semivariogram");
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
