#ifndef GRASS_SHELL_ASSIGNMENT_H
#define GRASS_SHELL_ASSIGNMENT_H

#include <stdio.h>

inline void write_shell_assignment(FILE *stream, const char *name,
                                   const char *value, const char *ending)
{
    fprintf(stream, "%s='", name);
    for (const char *character = value; *character; ++character)
        if (*character == '\'')
            fputs("'\\''", stream);
        else
            fputc(*character, stream);
    fputc('\'', stream);
    fputs(ending, stream);
}

#endif
