/* @(#)main.c	1.0   11/10/88
* Created by:  R.Glenn, SCS
*/
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

/* Read the inclusive, one-based key columns for each input file. */
static bool columns(int file, size_t &first, size_t &last)
{
    size_t begin;
    std::string line;
    std::cout << "\nFor file " << file << " match beginning at column? ";
    if (!std::getline(std::cin, line) || line.empty())
        return false;
    std::istringstream from(line);
    std::cout << "To column? ";
    if (!std::getline(std::cin, line) || line.empty())
        return false;
    std::istringstream to(line);
    if (!(from >> begin) || !(to >> last) || !begin || last < begin)
        return false;
    first = begin - 1;
    return true;
}

int main()
{
    std::cout << "\nCreate a new file by merging matching columns from two files.\n";
    std::string first, second, output;

    /* Open input 1, input 2, and the output ASCII files. */
    std::cout << "Enter the name of the first file (return to cancel): ";
    if (!std::getline(std::cin, first) || first.empty())
        return EXIT_SUCCESS;
    std::ifstream input_first(first);
    if (!input_first) {
        std::cerr << "Cannot open input file <" << first << ">\n";
        return EXIT_FAILURE;
    }
    std::cout << "Enter the name of the second file (return to cancel): ";
    if (!std::getline(std::cin, second) || second.empty())
        return EXIT_SUCCESS;
    std::ifstream input_second(second);
    if (!input_second) {
        std::cerr << "Cannot open input file <" << second << ">\n";
        return EXIT_FAILURE;
    }
    std::cout << "Enter the name of the output file (return to cancel): ";
    if (!std::getline(std::cin, output) || output.empty())
        return EXIT_SUCCESS;

    /* Columns to compare in the two files. */
    size_t first_begin, first_end, second_begin, second_end;
    if (!columns(1, first_begin, first_end) || !columns(2, second_begin, second_end))
        return EXIT_SUCCESS;

    /* The first matching record in the second file supplies the suffix. */
    std::map<std::string, std::string> suffixes;
    std::string row;
    while (std::getline(input_second, row)) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        if (row.size() >= second_end)
            suffixes.emplace(row.substr(second_begin, second_end - second_begin),
                             row.substr(second_end));
    }
    if (!input_second.eof() || first == output || second == output)
        return EXIT_FAILURE;
    std::ofstream joined(output);
    if (!joined) {
        std::cerr << "Cannot open output file <" << output << ">\n";
        return EXIT_FAILURE;
    }

    std::cout << "\nMerge: started ";
    while (std::getline(input_first, row)) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        joined << row;
        if (row.size() >= first_end) {
            const std::map<std::string, std::string>::const_iterator match =
                suffixes.find(row.substr(first_begin, first_end - first_begin));
            if (match != suffixes.end())
                joined << match->second;
        }
        joined << '\n';
    }
    joined.close();
    if (!input_first.eof() || !joined)
        return EXIT_FAILURE;
    std::cout << "completed\n";
    return EXIT_SUCCESS;
}
