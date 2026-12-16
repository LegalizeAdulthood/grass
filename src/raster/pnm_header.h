#ifndef GRASS_PNM_HEADER_H
#define GRASS_PNM_HEADER_H

#include <charconv>
#include <cctype>
#include <cstdio>
#include <string>

inline int pnm_skip_space(FILE *file)
{
    int ch = fgetc(file);
    while (ch != EOF) {
        if (ch == '#') {
            do {
                ch = fgetc(file);
            } while (ch != EOF && ch != '\n' && ch != '\r');
        }
        else if (!std::isspace(ch))
            break;
        else
            ch = fgetc(file);
    }
    return ch;
}

inline std::string pnm_token(FILE *file)
{
    std::string token;
    int ch = pnm_skip_space(file);
    while (ch != EOF && ch != '#' && !std::isspace(ch)) {
        token += static_cast<char>(ch);
        ch = fgetc(file);
    }
    if (ch == '#') {
        do {
            ch = fgetc(file);
        } while (ch != EOF && ch != '\n' && ch != '\r');
    }
    /* Treat a CRLF header separator as one line break. */
    if (ch == '\r') {
        const int next = fgetc(file);
        if (next != '\n' && next != EOF)
            ungetc(next, file);
    }
    return token;
}

inline bool pnm_integer(FILE *file, int &value)
{
    const std::string token = pnm_token(file);
    const char *end = token.data() + token.size();
    const std::from_chars_result converted = std::from_chars(token.data(), end, value);
    return converted.ec == std::errc{} && converted.ptr == end;
}

#endif
