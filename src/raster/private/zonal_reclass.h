#ifndef GRASS_ZONAL_RECLASS_H
#define GRASS_ZONAL_RECLASS_H

#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>
#include "../r.reclass/cmd/rule.h"
#include "run_command.h"

inline FILE *open_zonal_statistics(const char *executable, char *base, char *base_mapset,
                                  char *cover, char *cover_mapset, char *filename)
{
    const std::filesystem::path directory = std::filesystem::path(executable).parent_path();
    const std::string program = (directory / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
    char *base_name = G_fully_qualified_name(base, base_mapset);
    char *cover_name = G_fully_qualified_name(cover, cover_mapset);
    const std::string input = std::string("input=") + base_name + ',' + cover_name;
    G_free(base_name);
    G_free(cover_name);
    if (run_command(program, {program, "-ani", input, "fs=space",
                             std::string("output=") + filename}) != 0) {
        std::remove(filename);
        G_fatal_error("Error running r.stats");
    }
    FILE *statistics = fopen(filename, "r");
    if (!statistics) {
        std::remove(filename);
        G_fatal_error("Unable to open zonal statistics");
    }
    return statistics;
}

inline int apply_zonal_reclass(FILE *source, char *base, char *base_mapset, char *target)
{
    if (fflush(source) != 0 || fseek(source, 0, SEEK_SET) != 0)
        G_fatal_error("Unable to read temporary zonal rules");

    char title[] = "";
    struct Categories categories;
    G_init_cats(0, title, &categories);
    RULE *rules = nullptr;
    RULE *tail = nullptr;
    char line[1024];
    while (G_getl(line, sizeof(line), source))
        if (parse(line, &rules, &tail, &categories) < 0)
            G_fatal_error("Invalid generated reclass rule");
    if (ferror(source))
        G_fatal_error("Unable to read temporary zonal rules");
    fclose(source);
    if (!rules)
        G_fatal_error("No zones have cover values");
    const int status = reclass(base, base_mapset, target, rules, &categories, nullptr);
    while (rules) {
        RULE *next = rules->next;
        G_free(rules);
        rules = next;
    }
    G_free_cats(&categories);
    return status < 0 ? 1 : 0;
}

#endif
