#include <string>
#include <stdio.h>
#include <string.h>
#include "gis.h"

int output (FILE *out, const char *label, const char *value)
{
    std::string contents(value);
    G_strip(contents.data());
    const std::string field = std::string(label) + ':';
    fprintf(out, "%-20s %s\n", field.c_str(), contents.c_str());

    return 0;
}
