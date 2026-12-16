/*
 * $Id$
 */

#include <algorithm>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>
#include "coin.h"
#include "run_command.h"

int make_coin(int verbose)
{
    struct Stats {
        long cat1;
        long cat2;
        long count;
        double area;
    };
    const std::filesystem::path directory = std::filesystem::path(coin_executable).parent_path();
    const std::string program = (directory / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
    if (verbose)
        fprintf(stderr, "\n\nTabulating Coincidence between '%s' and '%s'\n", map1name, map2name);
    char *first_name = G_fully_qualified_name(map1name, mapset1);
    char *second_name = G_fully_qualified_name(map2name, mapset2);
    const std::string layers = std::string("input=") + first_name + ',' + second_name;
    G_free(first_name);
    G_free(second_name);
    char *statistics = G_tempfile();
    const int status = run_command(program, {program, verbose ? "-anrci" : "-anrciq",
        "fs=:", layers, std::string("output=") + statistics});
    if (status != 0) {
        std::remove(statistics);
        G_fatal_error("Unable to run r.stats");
    }
    FILE *source = fopen(statistics, "r");
    if (!source)
        G_fatal_error("Unable to open r.stats output");

    /* Find the category values in both files. */
    std::vector<Stats> rows;
    static std::vector<long> first;
    static std::vector<long> second;
    first.clear();
    second.clear();
    Stats item;
    char line[512];
    while (fgets(line, sizeof(line), source)) {
        if (sscanf(line, "%ld:%ld:%lf:%ld", &item.cat1, &item.cat2,
                   &item.area, &item.count) != 4)
            G_fatal_error("Unexpected output from r.stats");
        rows.push_back(item);
        first.push_back(item.cat1);
        second.push_back(item.cat2);
    }
    const bool complete = !ferror(source);
    fclose(source);
    std::remove(statistics);
    G_free(statistics);
    if (!complete)
        G_fatal_error("Unable to read r.stats output");

    /* Sort and collapse the lists so each category appears only once. */
    std::sort(first.begin(), first.end());
    std::sort(second.begin(), second.end());
    first.erase(std::unique(first.begin(), first.end()), first.end());
    second.erase(std::unique(second.begin(), second.end()), second.end());
    if (first.empty() || second.empty())
        G_fatal_error("The rasters have no overlapping cells with data");

    /* Put the smaller set of categories across and the larger set down. */
    const bool reversed = first.size() > second.size();
    if (reversed) {
        first.swap(second);
        std::swap(map1name, map2name);
        std::swap(mapset1, mapset2);
    }

    static std::vector<stats_table> entries;
    if (second.size() > static_cast<size_t>(std::numeric_limits<int>::max()) / first.size())
        G_fatal_error("Coincidence table has too many entries");
    entries.assign(first.size() * second.size(), {});
    table = entries.data();
    catlist1 = first.data();
    catlist2 = second.data();
    ncat1 = static_cast<int>(first.size());
    ncat2 = static_cast<int>(second.size());
    title1 = G_get_cell_title(map1name, mapset1);
    title2 = G_get_cell_title(map2name, mapset2);

    /* Determine where no data (category 0) is. */
    const std::vector<long>::iterator zero1 = std::find(first.begin(), first.end(), 0);
    const std::vector<long>::iterator zero2 = std::find(second.begin(), second.end(), 0);
    no_data1 = zero1 == first.end() ? -1 : static_cast<int>(zero1 - first.begin());
    no_data2 = zero2 == second.end() ? -1 : static_cast<int>(zero2 - second.begin());

    /* Locate the category indices and insert the coincidence count and area. */
    for (const Stats &row : rows) {
        const long col = reversed ? row.cat2 : row.cat1;
        const long line_category = reversed ? row.cat1 : row.cat2;
        const size_t col_pos = std::lower_bound(first.begin(), first.end(), col) - first.begin();
        const size_t row_pos = std::lower_bound(second.begin(), second.end(), line_category) - second.begin();
        entries[row_pos * first.size() + col_pos] = {row.count, row.area};
    }
    return 0;
}
