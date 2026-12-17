#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

#include "sw_defs.h"

namespace
{
FILE *input_stream = stdin;

bool read_point(Point &point)
{
    const int fields = fscanf(input_stream, "%lf %lf", &point.x, &point.y);
    if (fields == EOF && !ferror(input_stream))
        return false;
    if (fields != 2 || !std::isfinite(point.x) || !std::isfinite(point.y))
        throw std::runtime_error("Invalid coordinates in s.sweep input");
    return true;
}

void read_sites(std::vector<Site> &records, bool declared_order)
{
    Point coordinates{};
    int declared_count = 0;
    if (declared_order)
    {
        if (fscanf(input_stream, "%d %lf %lf %lf %lf", &declared_count,
                   &xmin, &xmax, &ymin, &ymax) != 5 || declared_count < 0)
            throw std::runtime_error("Invalid sorted s.sweep header");
    }

    while (read_point(coordinates))
    {
        if (records.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max() - 4))
            throw std::runtime_error("Too many s.sweep input sites");
        const int index = static_cast<int>(records.size());
        records.push_back({coordinates, index, 0});
    }
    if (declared_order && records.size() != static_cast<std::size_t>(declared_count))
        throw std::runtime_error("Sorted s.sweep header differs from the record count");

    /* Sort sites by y, then x, retaining their originating site indexes. */
    const auto ordered = [](const Site &left, const Site &right) {
        return left.coord.y == right.coord.y ? left.coord.x < right.coord.x :
                                              left.coord.y < right.coord.y;
    };
    if (declared_order && !std::is_sorted(records.begin(), records.end(), ordered))
        throw std::runtime_error("s.sweep -s expects points sorted by northing and easting");
    if (!declared_order)
        std::stable_sort(records.begin(), records.end(), ordered);

    /* Remove duplicate sites that would break the Voronoi algorithm. */
    records.erase(std::unique(records.begin(), records.end(), [](const Site &left, const Site &right) {
        return left.coord.x == right.coord.x && left.coord.y == right.coord.y;
    }), records.end());

    if (!records.empty())
    {
        // Calculate bounds from the records instead of trusting estimates in the header.
        ymin = records.front().coord.y;
        ymax = records.back().coord.y;
        xmin = xmax = records.front().coord.x;
        for (const Site &site : records)
        {
            xmin = std::min(xmin, site.coord.x);
            xmax = std::max(xmax, site.coord.x);
        }
    }
}

/* Return a single in-storage site. */
Site *nextone()
{
    return siteidx < nsites ? &sites[siteidx++] : nullptr;
}
}

int main(int argc, char **argv)
{
    try
    {
        std::unique_ptr<FILE, decltype(&fclose)> file(nullptr, fclose);
        for (int index = 1; index < argc; ++index)
        {
            const char *argument = argv[index];
            if (std::strcmp(argument, "--input") == 0)
            {
                if (index + 1 >= argc || file)
                    throw std::runtime_error("s.sweep --input expects one file name");
                file.reset(fopen(argv[++index], "r"));
                if (!file)
                    throw std::runtime_error("Cannot open s.sweep input");
                input_stream = file.get();
                continue;
            }
            if (argument[0] != '-' || argument[1] == '\0')
                throw std::runtime_error("Unexpected s.sweep argument");
            for (const char *flag = argument + 1; *flag; ++flag)
            {
                switch (*flag)
                {
                case 'd': debug = 1; break;
                case 's': sorted = 1; break;
                case 't': triangulate = 1; break;
                case 'p': plot = 1; break;
                default: throw std::runtime_error("Unknown s.sweep option");
                }
            }
        }

        std::vector<Site> records;
        read_sites(records, sorted != 0);
        if (records.empty())
            throw std::runtime_error("No s.sweep sites found");
        sites = records.data();
        nsites = static_cast<int>(records.size());
        siteidx = 0;
        freeinit(&sfl, sizeof(Site));
        geominit();
        if (plot)
            plotinit();
        voronoi(triangulate, nextone);
        return fflush(stdout) == EOF ? EXIT_FAILURE : EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        fprintf(stderr, "%s\n", error.what());
        return EXIT_FAILURE;
    }
}
