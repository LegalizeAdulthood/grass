#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "global.h"

#include "../run_command.h"

static int run_stats(const char *report_program)
{
    std::string flags("-acr");
    /* If masking is disabled, r.stats needs a separate mask bypass. */
    if (!verbose) flags += 'q';
    if (no_nulls) flags += 'n';
    if (no_nulls_all) flags += 'N';
    if (as_int) flags += 'i';
    if (cat_ranges) flags += 'C';

    std::string input("input=");
    for (int i = 0; i < nlayers; ++i) {
        if (i)
            input += ',';
        input += layers[i].name;
        input += '@';
        input += layers[i].mapset;
    }
    const std::filesystem::path parent = std::filesystem::path(report_program).parent_path();
    const std::string program = (parent / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
    std::vector<std::string> arguments{program, flags, "fs=:", input,
                                       std::string("output=") + stats_file};
    if (!cat_ranges && nsteps != 255)
        arguments.push_back("nsteps=" + std::to_string(nsteps));

    return run_report_command(program, arguments);
}

static void invalid_stats()
{
    if (stats_flag == EVERYTHING)
        std::remove(stats_file);
    G_fatal_error("Invalid r.stats output in <%s>", stats_file);
}

int get_stats(const char *report_program)
{
    if (stats_flag == EVERYTHING)
        stats_file = G_tempfile();

    if (stats_flag != REPORT_ONLY && run_stats(report_program)) {
        if (stats_flag == EVERYTHING)
            std::remove(stats_file);
        G_warning("r.stats failed to produce statistics");
        return 1;
    }
    if (stats_flag == STATS_ONLY)
        return 0;

    std::ifstream input(stats_file);
    if (!input) {
        if (stats_flag == EVERYTHING)
            std::remove(stats_file);
        G_fatal_error("Cannot open statistics file <%s>", stats_file);
    }
    std::string line;
    char separator[] = ":";
    while (std::getline(input, line)) {
        char **tokens = G_tokenize(line.data(), separator);
        if (G_number_of_tokens(tokens) != nlayers + 2) {
            input.close();
            invalid_stats();
        }

        const int index = nstats++;
        Gstats = static_cast<GSTATS *>(G_realloc(Gstats, nstats * sizeof(GSTATS)));
        Gstats[index].cats = static_cast<CELL *>(G_calloc(nlayers, sizeof(CELL)));
        for (int layer = 0; layer < nlayers; ++layer) {
            CELL &category = Gstats[index].cats[layer];
            if (sscanf(tokens[layer], "%d", &category) != 1) {
                if (tokens[layer][0] != '*') {
                    input.close();
                    invalid_stats();
                }
                G_set_c_null_value(&category, 1);
            }
        }
        if (sscanf(tokens[nlayers], "%lf", &Gstats[index].area) != 1 ||
            sscanf(tokens[nlayers + 1], "%ld", &Gstats[index].count) != 1) {
            input.close();
            invalid_stats();
        }
        G_free_tokens(tokens);
    }
    if (!input.eof()) {
        input.close();
        invalid_stats();
    }
    input.close();
    if (stats_flag == EVERYTHING)
        std::remove(stats_file);

    return 0;
}
