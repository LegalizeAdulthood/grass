#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>
#include "global.h"
#include "run_command.h"

#define PAGE_LENGTH 66

static int run(int page_length, const char *path)
{
    const std::string program = (std::filesystem::path(G_gisbase()) /
        GRASS_REPORT_DIRECTORY / ("v.report" GRASS_EXECUTABLE_SUFFIX)).string();
    std::string selected;
    for (int i = 0; units[i].name[0]; ++i)
        if (units[i].marked[0]) {
            if (!selected.empty())
                selected += ',';
            selected += units[i].code;
        }
    std::vector<std::string> arguments{program, "-q",
        std::string("map=") + layer[0].name + '@' + layer[0].mapset,
        std::string("type=") + layer[0].type,
        "pl=" + std::to_string(page_length)};
    if (!selected.empty())
        arguments.push_back("units=" + selected);
    FILE *output = fopen(path, "w");
    if (!output)
        return 1;
    const int status = run_command(program, arguments, output);
    const int close_status = fclose(output);
    if (status != 0 || close_status != 0)
        G_warning("Error running v.report");
    return status != 0 || close_status != 0;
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

    if (!full || run(0, report_file))
        return 1;

    /* See if a report was generated before handing it to the pager. */
    std::error_code error;
    if (std::filesystem::file_size(report_file, error) == 0 || error)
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
        if (run(page_length, name))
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
        if (run(page_length, report_file))
            return 1;
        if (send_report(*answer ? answer : "lpr"))
            return 1;
    }
    return 0;
}
