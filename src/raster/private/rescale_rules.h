#ifndef GRASS_RESCALE_RULES_H
#define GRASS_RESCALE_RULES_H

#include <cerrno>
#include <cstdlib>
#include <limits>
#include "../r.reclass/cmd/rule.h"

inline CELL rescale_category(const char *text)
{
    char *end;
    errno = 0;
    const long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end ||
        value <= std::numeric_limits<CELL>::min() ||
        value > std::numeric_limits<CELL>::max())
        G_fatal_error("Invalid category <%s>", text);
    return static_cast<CELL>(value);
}

inline void write_rescale_rule(FILE *rules, CELL first, CELL last, CELL result)
{
    if (fprintf(rules, "%d thru %d = %d %d", first, last, result, first) < 0)
        G_fatal_error("Unable to write rescale rules");
    if (last != first && fprintf(rules, " thru %d", last) < 0)
        G_fatal_error("Unable to write rescale rule range");
    if (fputc('\n', rules) == EOF)
        G_fatal_error("Unable to finish rescale rule");
}

inline int apply_rescale_rules(FILE *source, char *input, char *mapset,
                               char *output, char *title)
{
    if (fflush(source) != 0 || fseek(source, 0, SEEK_SET) != 0)
        G_fatal_error("Unable to read rescale rules");

    char empty_title[] = "";
    struct Categories categories;
    G_init_cats(0, empty_title, &categories);
    RULE *rules = nullptr;
    RULE *tail = nullptr;
    char line[1024];
    while (G_getl(line, sizeof(line), source))
        if (parse(line, &rules, &tail, &categories) < 0)
            G_fatal_error("Invalid generated rescale rule <%s>", line);
    const bool complete = !ferror(source);
    fclose(source);
    if (!complete || !rules)
        G_fatal_error("No rescale mappings were produced");

    const int result = reclass(input, mapset, output, rules, &categories, title);
    while (rules) {
        RULE *next = rules->next;
        G_free(rules);
        rules = next;
    }
    G_free_cats(&categories);
    return result < 0 ? 1 : 0;
}

#endif
