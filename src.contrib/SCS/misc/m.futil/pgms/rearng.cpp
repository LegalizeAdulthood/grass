/* @(#)main.c	1.0   11/10/88
* Created by:  R.Glenn, SCS
*/
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct ColumnMove {
    size_t count;
    size_t source;
    size_t destination;
};

static bool read_column(const char *prompt, size_t &value)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line) || line.empty())
        return false;
    std::istringstream field(line);
    return (field >> value) && value > 0 && value <= 2048;
}

int main()
{
    std::cout << "\nCreate a new file by moving characters from column to column.\n";
    std::string input_name, output_name;

    /* Open the input and output ASCII files. */
    std::cout << "Enter the name of the input file (return to cancel): ";
    if (!std::getline(std::cin, input_name) || input_name.empty())
        return EXIT_SUCCESS;
    std::ifstream input(input_name);
    if (!input) {
        std::cerr << "Cannot open input file <" << input_name << ">\n";
        return EXIT_FAILURE;
    }
    std::cout << "Enter the name of the output file (return to cancel): ";
    if (!std::getline(std::cin, output_name) || output_name.empty())
        return EXIT_SUCCESS;

    /* Process the columns to be rearranged and calculate the output width. */
    std::vector<ColumnMove> moves;
    size_t width = 0;
    while (moves.size() < 25) {
        ColumnMove move;
        std::cout << "\nFor change " << moves.size() + 1 << ": ";
        if (!read_column("Number of characters to move? ", move.count) ||
            !read_column("Beginning at column? ", move.source) ||
            !read_column("To column? ", move.destination))
            break;
        --move.source;
        --move.destination;
        if (move.source + move.count > 2048 || move.destination + move.count > 2048) {
            std::cerr << "A move extends past column 2048\n";
            return EXIT_FAILURE;
        }
        width = std::max(width, move.destination + move.count);
        moves.push_back(move);
    }
    if (moves.size() == 25) {
        std::cout << "Maximum number of changes reached. Quit (y/[n])? ";
        std::string answer;
        if (std::getline(std::cin, answer) && !answer.empty() &&
            (answer[0] == 'y' || answer[0] == 'Y'))
            return EXIT_SUCCESS;
    }
    if (moves.empty())
        return EXIT_SUCCESS;
    if (input_name == output_name)
        return EXIT_FAILURE;
    std::ofstream output(output_name);
    if (!output) {
        std::cerr << "Cannot open output file <" << output_name << ">\n";
        return EXIT_FAILURE;
    }

    std::cout << "\nRe-arrange: started ";
    std::string row;
    /* Read each input record and fill any unused output columns with spaces. */
    while (std::getline(input, row)) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        row.resize(2048, ' ');
        std::string rearranged(width, ' ');
        for (const ColumnMove &move : moves)
            rearranged.replace(move.destination, move.count, row, move.source, move.count);
        output << rearranged << '\n';
    }
    output.close();
    if (!input.eof() || !output)
        return EXIT_FAILURE;
    std::cout << "completed\n";
    return EXIT_SUCCESS;
}
