/*
 * s.rand
 * Copyright (C) 1993-1995. James Darrell McCauley.
 *
 * Author: James Darrell McCauley darrell@mccauley-usa.com
 * 	                          http://mccauley-usa.com/
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * Modification History:
 *
 * $Id$
 *
 * s.rand v 0.5B <25 Jun 1995> Copyright (c) 1993-1995. James Darrell McCauley
 * <?? ??? 1993> - began coding and released test version (jdm)
 * <10 Jan 1994> - changed RAND_MAX for rand(), since it is different for
 *                 SunOS 4.1.x and Solaris 2.3. stdlib.h in the latter defines
 *                 RAND_MAX, but it doesn't in the former. v0.2B (jdm)
 * <02 Jan 1995> - clean Gmakefile, man page. added html v0.3B (jdm)
 * <25 Feb 1995> - cleaned 'gcc -Wall' warnings (jdm)
 * <25 Jun 1995> - new site API (jdm)
 * <13 Sep 2000> - released under GPL
 */

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>
#include <stdexcept>

#include "gis.h"
#include "site.h"
#include "site_file.h"

namespace
{
using Generator48 = std::linear_congruential_engine<std::uint64_t, 0x5deece66dULL,
                                                    0xbULL, 1ULL << 48>;

void generate_sites(FILE *output, Cell_head &window, int count, bool drand, unsigned seed)
{
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(CELL_TYPE, 2, 0, 1), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Cannot allocate site record");

    // drand48 expands the low 32 seed bits into the initial 48-bit state.
    Generator48 alternate((static_cast<std::uint64_t>(seed & 0xffffffffULL) << 16) | 0x330eULL);
    std::srand(seed);
    const auto fraction = [&]() -> double {
        if (drand)
            return (static_cast<double>(alternate()) + 0.5) / (1ULL << 48);
        return (std::rand() + 0.5) / (RAND_MAX + 1.0);
    };

    for (int index = 1; index <= count; ++index)
    {
        site->east = window.east + fraction() * (window.west - window.east);
        site->north = window.south + fraction() * (window.north - window.south);
        site->ccat = index;
        site->dbl_att[0] = index;
        if (G_site_put(output, site.get()) != 0 || ferror(output))
            throw std::runtime_error("Cannot write random sites");
    }
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Generate a random sites list within the current region.";

    Option *output = G_define_option();
    output->key = "sites";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Sites list to create, or - for standard output";
    output->gisprompt = "any,site_lists,sites";

    Option *count = G_define_option();
    count->key = "n";
    count->type = TYPE_INTEGER;
    count->required = YES;
    count->description = "Number of sites to create";
    count->options = "1-32767";

    Flag *drand = G_define_flag();
    drand->key = 'd';
    drand->description = "Use the drand48 generator (default: rand)";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    try
    {
        Cell_head window{};
        G_get_window(&window);
        const unsigned seed = std::random_device{}();
        const int samples = std::atoi(count->answer);
        if (std::strcmp(output->answer, "-") == 0 || std::strcmp(output->answer, "stdout") == 0)
        {
            generate_sites(stdout, window, samples, drand->answer != 0, seed);
            if (fflush(stdout) == EOF)
                throw std::runtime_error("Cannot flush random sites");
        }
        else
        {
            SiteFile sites(output->answer);
            generate_sites(sites.stream(), window, samples, drand->answer != 0, seed);
            sites.publish();
        }
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
