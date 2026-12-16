#include "externs.h"
#include "local_proto.h"

static int display1(std::FILE *output)
{
    fprintf(output, "Available mapsets:");
    for (std::size_t n = 0; n < mapset_name.size(); ++n)
    {
        fputc(n % 4 ? ' ' : '\n', output);
        fprintf(output, "%2zu %-15s", n + 1, mapset_name[n].c_str());
    }
    fprintf(output, "\n");
    if (mapset_name.empty())
        fprintf(output, "** no mapsets **\n");
    fprintf(output, "\n");
    return 0;
}

static int display2(std::FILE *output)
{
    int nleft = 78;
    for (const std::string &name : mapset_name)
    {
        const int len = static_cast<int>(name.size());
        if (len > nleft)
        {
            fprintf(output, "\n");
            nleft = 78;
        }
        fprintf(output, "%s ", name.c_str());
        nleft -= len + 1;
    }
    fprintf(output, "\n");
    return 0;
}

int display_available_mapsets(int verbose, std::FILE *output)
{
    return verbose ? display1(output) : display2(output);
}
