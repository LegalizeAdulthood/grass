#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "fast_header.h"
#include "imagery_frontend.h"
#include "vask.h"

namespace
{
struct Window
{
    int first_row = 0, last_row = 0;
    int first_column = 0, last_column = 0;
};

Window ask_window()
{
    Window view;
    while (true)
    {
        V_clear();
        V_line(1, "THEMATIC MAPPER EXTRACT");
        V_line(3, "Please select the region of the image to extract");
        V_line(6, "First row:");
        V_line(7, "Last row:");
        V_line(9, "First column:");
        V_line(10, "Last column:");
        V_ques(&view.first_row, 'i', 6, 15, 7);
        V_ques(&view.last_row, 'i', 7, 15, 7);
        V_ques(&view.first_column, 'i', 9, 15, 7);
        V_ques(&view.last_column, 'i', 10, 15, 7);
        I_v_exec();
        if (view.first_row > 0 && view.last_row >= view.first_row &&
            view.first_column > 0 && view.last_column >= view.first_column)
            return view;
        if (!view.first_row && !view.last_row && !view.first_column && !view.last_column)
            exit(EXIT_SUCCESS);
        fprintf(stderr, "Enter positive row and column ranges\n");
    }
}

void ask_title(char (&title)[75])
{
    V_clear();
    V_line(3, "TITLE FOR THE EXTRACTED IMAGERY");
    V_ques(title, 's', 5, 3, sizeof(title) - 1);
    I_v_exec();
    G_strip(title);
}

std::string band_numbers(const int *wanted)
{
    std::string result;
    for (int band = 0; band < tm_fast::max_bands; band++)
    {
        if (wanted[band])
        {
            if (!result.empty())
                result += ',';
            result += std::to_string(band + 1);
        }
    }
    return result;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    I_must_be_imagery_projection();
    G_clear_screen();
    char path[1024];
    if (!I_ask("Enter a tape device or raw TM fast-format file: ", path, 0))
        return EXIT_FAILURE;
    const std::unique_ptr<int, decltype(&G_free)> wanted(I_ask_bands(tm_fast::max_bands), G_free);
    std::vector<std::string> options{
        std::string("input=") + path, std::string("group=") + I_bandname_prefix(),
        std::string("bands=") + band_numbers(wanted.get())
    };

    char window_question[] = "Would you like to specify the extraction window? ";
    if (G_yes(window_question, 1))
    {
        const Window window = ask_window();
        options.push_back("rows=" + std::to_string(window.first_row) + "-" + std::to_string(window.last_row));
        options.push_back("cols=" + std::to_string(window.first_column) + "-" + std::to_string(window.last_column));
    }

    char title[75] = "TM Imagery File Extracted From Tape";
    fprintf(stderr, "Current title: %s\n", title);
    char title_question[] = "Would you like to change the title? ";
    if (G_yes(title_question, 1))
        ask_title(title);
    options.push_back(std::string("title=") + title);

    char progress_question[] = "Show extraction progress? ";
    if (!G_yes(progress_question, 1))
        options.push_back("-q");
    return run_imagery_command("i.tape.tm.fast", options);
}
