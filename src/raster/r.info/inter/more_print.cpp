#include <cstdlib>
#include <filesystem>
#include <string>
#include "gis.h"
#include "local_proto.h"

static bool copy_report(FILE *input, FILE *output)
{
    rewind(input);
    char buffer[4096];
    size_t count;
    while ((count = fread(buffer, 1, sizeof(buffer), input)) > 0) {
        if (fwrite(buffer, 1, count, output) != count)
            return false;
    }
    return !ferror(input) && fflush(output) == 0;
}

int more_print(FILE *report)
{
    const char *pager = std::getenv("GRASS_PAGER");
    FILE *pipe = (pager && *pager) ? G_popen(pager, "w") : nullptr;
    G_clear_screen();
    if (pipe) {
        copy_report(report, pipe);
        if (G_pclose(pipe) != 0)
            copy_report(report, stdout);
    }
    else if (!copy_report(report, stdout))
        return 1;

    if (G_yes("Do you wish to print this report out? ", 0)) {
        pipe = G_popen("lpr", "w");
        if (!pipe)
            G_warning("Cannot start lpr");
        else {
            const bool copied = copy_report(report, pipe);
            if (G_pclose(pipe) != 0 || !copied)
                G_warning("Cannot print the report");
        }
    }

    while (G_yes("Do you wish to save this report in a file? ", 0)) {
        char name[1024];
        fprintf(stdout, "Enter the file name --> ");
        if (!G_gets(name))
            return 0;
        G_strip(name);
        if (!*name)
            continue;

        std::filesystem::path path(name);
        if (path.is_relative())
            path = std::filesystem::path(G_home()) / path;
        const std::string destination = path.string();
        FILE *file = fopen(destination.c_str(), "w");
        if (!file) {
            G_warning("Cannot open <%s>", destination.c_str());
            return 1;
        }
        const bool copied = copy_report(report, file);
        if (fclose(file) != 0 || !copied) {
            G_warning("Cannot save the report to <%s>", destination.c_str());
            return 1;
        }
        fprintf(stdout, "Report saved in <%s>\n", destination.c_str());
        break;
    }
    return 0;
}
