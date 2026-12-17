/*-s.probplot
**
** Author: James Darrell McCauley darrell@mccauley-usa.com
** 	                          http://mccauley-usa.com/
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
**
** $Id$
**
** Modification History:
** 0.1B <14 Oct 1994> first version
** 0.2B <17 Oct 1994> corrected small error in Gmakefile (jdm)
**      Thanks to E.A. Koster <ekoster@let.rug.nl> for noticing the problem.
** 0.3B <02 Jan 1995> added version.h, cleaned man page, added html (jdm)
** 0.4B <25 Feb 1995> cleaned 'gcc -Wall' warnings (jdm)
** <13 Sep 2000> released under GPL
**/

// s.probplt v 0.4B <25 Feb 1995>; Copyright (c) 1994-1995. James Darrell McCauley

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <locale>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "gis.h"
#include "readsites.h"
#include "site_plot.h"

double inverse_normal(double probability);

namespace
{
std::string instructions(bool lognormal, bool compact)
{
    // The table keeps the original probability labels on a normal deviate scale.
    std::ostringstream output;
    output << "set size 1,0.9\nset grid\nset title '"
           << (lognormal ? "Lognormal" : "Normal") << " Probability Plot'\n"
           << "set nozeroaxis\nset yrange [-3.71899:3.71899]\n"
              "set ytics (\"1\" -2.32647, \"2\" -2.05386, \"5\" -1.64494, "
              "\"10\" -1.28165, \"20\" -0.841735, \"50\" 0, "
              "\"80\" 0.841735, \"90\" 1.28165, \"95\" 1.64494, "
              "\"98\" 2.05386, \"99\" 2.32647)\nset nokey\n";
    output << "set xlabel '" << (lognormal ? "log(Z)" : "Z") << "'\n"
           << "set ylabel 'Cum Freq (%)'\n";
    if (lognormal)
        output << "set logscale x\n";
    output << "plot sites_data using 1:2 title '' with "
           << (compact ? "dots" : "linespoints") << '\n';
    return output.str();
}

void probability_plot(std::vector<double> values, double width, bool lognormal, const char *name)
{
    std::sort(values.begin(), values.end());
    std::ostringstream data;
    data.imbue(std::locale::classic());
    data << "# X z p cumulative nsites\n";

    // Emit a cumulative probability at each occupied bin, from the lowest bin.
    std::size_t bins = 0;
    double previous = 0.0;
    for (std::size_t end = 0; end < values.size();)
    {
        const double bin = std::floor(values[end] / width);
        const double start = bin * width;
        if (!std::isfinite(start) || (lognormal && start <= 0.0))
            throw std::runtime_error("The selected width cannot represent an input bin");

        do
            ++end;
        while (end < values.size() && std::floor(values[end] / width) == bin);
        const double probability = end == values.size() ?
            (previous > 0.99 ? (previous + 1.0) / 2.0 : 0.99) :
            static_cast<double>(end) / static_cast<double>(values.size());
        data << start << ' ' << inverse_normal(probability) << ' ' << probability
             << ' ' << end << ' ' << values.size() << '\n';
        previous = probability;
        ++bins;
    }
    output_site_plot(name, data.str(), instructions(lognormal, bins > 50));
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Make a normal probability plot from a sites list.";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites list";
    input->gisprompt = "old,site_lists,sites,input";

    Option *width = G_define_option();
    width->key = "width";
    width->type = TYPE_DOUBLE;
    width->required = YES;
    width->description = "Width of histogram bins";

    Option *field = G_define_option();
    field->key = "field";
    field->type = TYPE_INTEGER;
    field->description = "Decimal attribute to plot";
    field->answer = "1";

    Option *graph = G_define_option();
    graph->key = "graph";
    graph->type = TYPE_STRING;
    graph->description = "Base name of the saved plot files";

    Flag *all = G_define_flag();
    all->key = 'a';
    all->description = "Use sites outside the current region";

    Flag *lognormal = G_define_flag();
    lognormal->key = 'l';
    lognormal->description = "Use a lognormal plot";

    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        const double bin_width = std::strtod(width->answer, nullptr);
        const int attribute = std::atoi(field->answer);
        if (!std::isfinite(bin_width) || bin_width <= 0)
            throw std::runtime_error("Bin width must be finite and positive");
        if (attribute < 1)
            throw std::runtime_error("Decimal attribute must have a positive index");

        char *mapset = G_find_file2("site_lists", input->answer, "");
        if (!mapset)
            throw std::runtime_error("Input sites list not found");
        FILE *source = G_fopen_sites_old(input->answer, mapset);
        if (!source)
            throw std::runtime_error("Cannot open input sites list");

        Cell_head window{};
        G_get_window(&window);
        Z *raw_sites = nullptr;
        const int count = G_readsites(source, all->answer != 0, quiet->answer == 0,
                                      attribute, &window, &raw_sites);
        const std::unique_ptr<Z, decltype(&G_free)> sites(raw_sites, G_free);
        if (count <= 0)
            throw std::runtime_error("No sites available for this plot");

        std::vector<double> values;
        values.reserve(count);
        for (int index = 0; index < count; ++index)
        {
            if (!std::isfinite(raw_sites[index].z) || (lognormal->answer && raw_sites[index].z <= 0))
                throw std::runtime_error("Site attribute cannot be plotted");
            values.push_back(raw_sites[index].z);
        }
        probability_plot(std::move(values), bin_width, lognormal->answer != 0,
                         graph->answer);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
