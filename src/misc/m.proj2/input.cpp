#include <cstddef>
#include <stdio.h>
#include "gis_terminal.h"
#include <string.h>
#include "geo.h"
#include "local_proto.h"

int
get_input (char (&blank1)[100], char (&word1)[256], char (&blank2)[100],
           char (&word2)[256], char (&rest)[512])
{
    char buf[1024];
    char *b;

    if (gis_isatty(0))
        fprintf (stderr, "> ");

    *blank1 = *blank2 = 0;
    *word1 = *word2 = *rest = 0;

    if(!fgets(buf,1024,stdin))
    {
	*buf = 0;
	return 0;
    }
    b = buf;


    const auto field = [&b](char *target, std::size_t capacity, bool whitespace) {
        std::size_t used = 0;
        while (*b && *b != '\n' && ((*b == ' ' || *b == '\t') == whitespace))
        {
            if (used + 1 < capacity)
                target[used++] = *b;
            ++b;
        }
        target[used] = '\0';
    };
    field(blank1, sizeof(blank1), true);
    field(word1, sizeof(word1), false);
    field(blank2, sizeof(blank2), true);
    field(word2, sizeof(word2), false);
    snprintf(rest, sizeof(rest), "%s", b);
    if (gis_isatty(0) && strcmp ("end", word1) == 0 && *word2 == 0)
	return 0;

    return 1;
}
