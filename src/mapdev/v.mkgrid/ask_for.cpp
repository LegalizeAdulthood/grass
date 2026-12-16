#include <cstdio>
#include <iostream>

#include "grid_input.h"
#include "local_proto.h"

bool ask_for_reply(const char *prompt, std::string &answer)
{
    fputs(prompt, stdout);
    fflush(stdout);
    if (!std::getline(std::cin, answer))
        return false;
    if (!answer.empty() && answer.back() == '\r')
        answer.pop_back();
    return true;
}

bool welcome_mat()
{
    puts("\nThis program creates a grid in a vector file for digitizing or display.\n"
         "Run v.support before using the grid.\n\n"
         "Information you will need:\n"
         "  1. The vector file name.\n"
         "  2. The number of rows and columns.\n"
         "  3. The lower left easting and northing of the grid.\n"
         "  4. The width and height of each cell.\n"
         "  5. The counter-clockwise rotation about the origin.\n"
         "  6. The category mode (const, rows, cols, or no categories).\n"
         "  7. The category value if using constant categories.\n");
    std::string answer;
    return ask_for_reply("Hit <RETURN> to continue ", answer);
}

bool ask_for_int(int &number, const char *prompt)
{
    std::string answer;
    while (ask_for_reply(prompt, answer)) {
        if (parse_grid_integer(answer.c_str(), number) && number > 0)
            return true;
        fputs("Enter a positive number.\n", stdout);
    }
    return false;
}

bool ask_for_double(double &number, const char *prompt)
{
    std::string answer;
    while (ask_for_reply(prompt, answer)) {
        if (parse_grid_angle(answer.c_str(), number))
            return true;
        fputs("Illegal input. Try again.\n", stdout);
    }
    return false;
}
