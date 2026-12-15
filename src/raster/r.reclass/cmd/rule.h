#include "gis.h"

#define RULE struct _rule_
RULE
{
    CELL target;
    CELL lo;
    CELL hi;
    RULE *next;
};
/* add_rule.c */
int add_rule(RULE **rule, CELL low, CELL high, CELL target);
/* parse.c */
int parse(char *line, RULE **rules, RULE **tail, struct Categories *categories);
/* reclass.c */
int reclass(char *source, char *mapset, char *target, RULE *rules,
            struct Categories *categories, char *title);
/* input.c */
int input(char *line);
bool reclass_stdin_is_terminal(void);
/* range.c */
int new_range(char *name, struct Reclass *table);
/* stats.c */
int new_stats(char *name, struct Reclass *table);
