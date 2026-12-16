#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>
#include "global.h"
#include "../run_command.h"

#define PAGE_LENGTH 66

static int no_nulls = 0;
static int no_nulls_all = 0;
static int as_int = 0;
static int cat_ranges = 0;
static int nsteps = 255;
static std::string null_label = "*";

static int run(int full, int page_length, const char *path, bool scientific)
{
    const std::string program = (std::filesystem::path(G_gisbase()) /
        GRASS_REPORT_DIRECTORY / ("r.report" GRASS_EXECUTABLE_SUFFIX)).string();
    std::string maps("map=");
    for (int i = 0; i < nlayers; ++i) {
        if (i)
            maps += ',';
        maps += layer[i].name;
        maps += '@';
        maps += layer[i].mapset;
    }

    std::vector<std::string> arguments{
        program, std::string(full ? "<" : ">") + stats_file,
        maps, "pl=" + std::to_string(page_length), "null=" + null_label
    };
    if (as_int)
        arguments.emplace_back("-i");
    else if (cat_ranges)
        arguments.emplace_back("-C");
    else if (nsteps != 255)
        arguments.push_back("nsteps=" + std::to_string(nsteps));

    if (!full) {
        if (no_nulls)
            arguments.emplace_back("-n");
        if (no_nulls_all)
            arguments.emplace_back("-N");
    }
    else {
        std::string selected;
        for (int i = 0; units[i].name[0]; ++i)
            if (units[i].marked[0]) {
                if (!selected.empty())
                    selected += ',';
                selected += units[i].code;
            }
        if (!selected.empty())
            arguments.push_back("units=" + selected);
        if (scientific)
            arguments.emplace_back("-e");
        arguments.push_back(std::string("output=") + path);
    }
    if (run_report_command(program, arguments) != 0) {
        G_warning("Error running r.report");
        return 1;
    }
    return 0;
}

static int send_report(const char *destination)
{
    FILE *input = fopen(report_file, "r");
    if (!input) {
        G_warning("Cannot read report <%s>", report_file);
        return 1;
    }
    FILE *output = destination && *destination ? G_popen(destination, "w") : stdout;
    if (!output) {
        fclose(input);
        return 1;
    }

    char data[4096];
    size_t count;
    bool copied = true;
    while ((count = fread(data, 1, sizeof(data), input)) > 0) {
        if (fwrite(data, 1, count, output) != count) {
            copied = false;
            break;
        }
    }
    copied = copied && !ferror(input);
    fclose(input);
    const int status = output == stdout ? fflush(output) : G_pclose(output);
    return !copied || status != 0;
}

int run_report(int full)
{
    char answer[1024];
    static int page_length = PAGE_LENGTH;

    if (!full) {
        no_nulls = G_yes("\nWould you like to filter out all NULL data?", -1);
        if (!no_nulls)
            no_nulls_all = G_yes(
                "\nWould you like to filter out cells where all input maps have NULL data?", -1);

        fprintf(stderr, "Enter the string representing no data cells [*] > ");
        if (!G_gets(answer))
            return 1;
        G_strip(answer);
        if (*answer)
            null_label = answer;

        bool fp = false;
        for (int i = 0; i < nlayers; ++i)
            if (G_raster_map_is_fp(layer[i].name, layer[i].mapset)) {
                fp = true;
                break;
            }
        if (fp) {
            as_int = G_yes("\nWould you like to read floating point maps as int ?", 0);
            if (!as_int) {
                fprintf(stderr, "\nEnter 0 to use category ranges, or the number of subdivisions.\n");
                for (;;) {
                    fprintf(stderr, "Number of subdivisions > ");
                    if (!G_gets(answer))
                        return 1;
                    if (sscanf(answer, "%d", &nsteps) == 1 && nsteps >= 0)
                        break;
                }
                if (nsteps == 0) {
                    cat_ranges = 1;
                    nsteps = 255;
                }
            }
        }
        return run(0, 0, nullptr, false);
    }

    bool scientific = false;
    for (int i = 0; i < 5; ++i)
        if (units[i].marked[0]) {
            scientific = G_yes(
                "\nWould you like to use scientific notation for very large numbers?", -1);
            break;
        }
    if (run(1, 0, report_file, scientific))
        return 1;
    const char *pager = std::getenv("GRASS_PAGER");
    if (send_report(pager) && (!pager || !*pager || send_report(nullptr)))
        return 1;

    if (G_yes("\nWould you like to save this report in a file? ", -1)) {
        char name[1024];
        for (;;) {
            fprintf(stderr, "Enter file name: ");
            if (!G_gets(name))
                return 1;
            if (!*name)
                continue;
            if (!std::filesystem::exists(name) ||
                G_yes((std::string(name) + " exists. Ok to overwrite? ").c_str(), -1))
                break;
        }
        fprintf(stderr, "If you want the report paginated, enter the number of lines per page.\n"
                        "Otherwise just hit RETURN\n> ");
        if (!G_gets(answer))
            return 1;
        if (sscanf(answer, "%d", &page_length) != 1 || page_length < 0)
            page_length = 0;
        if (run(1, page_length, name, scientific))
            return 1;
        fprintf(stderr, "Report saved in <%s>\n", name);
    }

    if (page_length <= 0)
        page_length = PAGE_LENGTH;
    if (G_yes("\nWould you like to print this report? ", -1)) {
        fprintf(stderr, "Enter the number of lines per page [%d] > ", page_length);
        if (!G_gets(answer))
            return 1;
        sscanf(answer, "%d", &page_length);
        if (page_length < 0)
            page_length = 0;
        fprintf(stderr, "Enter the printer command [lpr] > ");
        if (!G_gets(answer))
            return 1;
        G_strip(answer);
        if (run(1, page_length, report_file, scientific))
            return 1;
        if (send_report(*answer ? answer : "lpr"))
            return 1;
    }
    return 0;
}
