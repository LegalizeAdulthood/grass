/* Convert bivariate ASCII NAD27 to NAD83 tables to binary structure */
#ifndef lint
static const char SCCSID[]="@(#)nad2bin.c	4.2 93/08/25 GIE REL";
#endif
#include <cstddef>
#include <cstdio>
#include <limits>
#include <memory>
#include <vector>
#define PJ_LIB__
#include "projects.h"

namespace
{
constexpr double microseconds_to_radians = 4.848136811095359935899141023e-12;

bool read_grid(std::FILE *input, CTABLE &table, std::vector<FLP> &shifts)
{
    if (!std::fgets(table.id, sizeof table.id, input) ||
        std::fscanf(input, "%d %d %*d %lf %lf %lf %lf", &table.lim.lam, &table.lim.phi,
                    &table.ll.lam, &table.del.lam, &table.ll.phi, &table.del.phi) != 6 ||
        table.lim.lam <= 0 || table.lim.phi <= 0 ||
        table.lim.lam > std::numeric_limits<int>::max() / table.lim.phi)
        return false;

    table.ll.lam *= DEG_TO_RAD;
    table.ll.phi *= DEG_TO_RAD;
    table.del.lam *= DEG_TO_RAD;
    table.del.phi *= DEG_TO_RAD;
    shifts.reserve(static_cast<std::size_t>(table.lim.lam) * table.lim.phi);

    /* Load the table. Each row starts at zero and its first pair is absolute. */
    for (int row = 0; row < table.lim.phi; ++row)
    {
        int row_number;
        if (std::fscanf(input, "%d", &row_number) != 1 ||
            row_number != row || std::fgetc(input) != ':')
            return false;

        double longitude = 0;
        double latitude = 0;
        for (int column = 0; column < table.lim.lam; ++column)
        {
            long longitude_step;
            long latitude_step;
            if (std::fscanf(input, "%ld %ld", &longitude_step, &latitude_step) != 2)
                return false;
            longitude += longitude_step;
            latitude += latitude_step;
            shifts.push_back({static_cast<float>(longitude * microseconds_to_radians),
                              static_cast<float>(latitude * microseconds_to_radians)});
        }
    }
    return true;
}
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::fprintf(stderr, "usage: %s input.lla output\n", argv[0]);
        return 1;
    }

    const std::unique_ptr<std::FILE, decltype(&std::fclose)> input(
        std::fopen(argv[1], "r"), std::fclose);
    CTABLE table = {};
    std::vector<FLP> shifts;
    if (!input || !read_grid(input.get(), table, shifts))
    {
        std::fprintf(stderr, "Could not read NAD table %s\n", argv[1]);
        return 1;
    }

    std::FILE *output = std::fopen(argv[2], "wb");
    if (!output)
    {
        std::perror(argv[2]);
        return 1;
    }

    const bool written = std::fwrite(&table, sizeof table, 1, output) == 1 &&
        std::fwrite(shifts.data(), sizeof(FLP), shifts.size(), output) == shifts.size();
    const int closed = std::fclose(output);
    if (!written || closed != 0)
    {
        std::fprintf(stderr, "Could not write NAD table %s\n", argv[2]);
        return 1;
    }
    return 0; /* Normal completion. */
}
