#include <vector>
#include <stdlib.h>
#include "gis.h"
#include "method.h"

#define STATS "r.stats"
#define RECLASS "r.reclass"

#define MDEBUG(a) fprintf(stderr,"%s\n",a);



int o_distrib(char *base, char *cover, char *output, int use_categories)
{
    std::string path;
    FILE *source = open_method_stats(base, cover, "-cni", path);
    struct Count {
        long cover;
        long cells;
    };
    std::vector<Count> counts;
    long base_category, cover_category, cells;
    long zone = 0;
    double total = 0;
    const auto report = [&counts, &zone, &total]() {
        /* Stage 2 - Calculate cover percentages within the base category. */
        if (zone && total > 0)
            for (const Count &count : counts)
                fprintf(stdout, "%8ld %8ld %f\n", zone, count.cover, 100.0 * count.cells / total);
    };

    /* Stage 1 - Sum the counts within each base category. */
    while (fscanf(source, "%ld %ld %ld", &base_category, &cover_category, &cells) == 3) {
        if (zone != base_category) {
            report();
            counts.clear();
            total = 0;
            zone = base_category;
        }
        counts.push_back({cover_category, cells});
        total += cells;
    }
    report();
    close_method_stats(source, path);
    return fflush(stdout) == 0 ? 0 : 1;
}
