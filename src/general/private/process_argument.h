#ifndef GRASS_GENERAL_PROCESS_ARGUMENT_H
#define GRASS_GENERAL_PROCESS_ARGUMENT_H

#include <string>

inline std::string process_argument(const char *value)
{
    std::string argument = "\"";
    size_t backslashes = 0;
    for (const char *character = value; *character; ++character)
    {
        if (*character == '\\')
        {
            ++backslashes;
            continue;
        }
        argument.append(backslashes, '\\');
        if (*character == '"')
            argument.append(backslashes + 1, '\\');
        argument += *character;
        backslashes = 0;
    }
    argument.append(backslashes * 2, '\\');
    argument += '"';
    return argument;
}

#endif
