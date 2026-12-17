#include <string>
#include <string.h>
#include "gis.h"
#include <stdio.h>

int output (FILE *out, const char *label, const char *value)
{
    char text[100];
    snprintf(text, sizeof(text), "%s", value);
    G_strip(text);
    const std::string key = std::string(label) + ":";
    fprintf(out, "%-20s %s\n", key.c_str(), text);

    return 0;
}
