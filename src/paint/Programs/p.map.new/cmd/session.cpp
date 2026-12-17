#include <cstdio>
#include <string>
#include <vector>

#include "gis.h"
#include "local_proto.h"

namespace
{
std::string pending;
std::vector<std::string> session;
}

int add_to_session(int indent, char *text)
{
    accept();
    pending = indent ? "  " : "";
    pending += text;
    return 0;
}

int accept(void)
{
    if (!pending.empty())
    {
        session.push_back(pending);
        pending.clear();
    }
    return 0;
}

int reject(void)
{
    pending.clear();
    return 0;
}

int print_session(FILE *output)
{
    for (const std::string &line : session)
        if (fprintf(output, "%s\n", line.c_str()) < 0)
            return 1;
    return 0;
}
