/*
 *   Created by : R.L.Glenn
 *
 */
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

/* Read the block size and record length from the interactive prompts. */
static bool length(const char *prompt, size_t &value)
{
    std::cerr << prompt;
    std::string line;
    if (!std::getline(std::cin, line) || line.empty())
        return false;
    std::istringstream field(line);
    return (field >> value) && value > 0 && value <= 8192;
}

int main()
{
    /* Establish the input stream. */
    std::cerr << "Enter file name: ";
    std::string name;
    if (!std::getline(std::cin, name) || name.empty())
        return EXIT_SUCCESS;

    size_t block_size, record_size;
    for (;;) {
        if (!length("Enter input block size: ", block_size) ||
            !length("Enter output record length: ", record_size))
            return EXIT_SUCCESS;
        if (block_size % record_size == 0)
            break;
        std::cerr << "Block size must be a multiple of record length\n";
    }

    std::ifstream input(name);
    if (!input) {
        std::cerr << "Cannot open file <" << name << ">\n";
        return EXIT_FAILURE;
    }

    /* Split each block into fixed-width records and remove trailing padding. */
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        for (size_t block = 0; block < line.size(); block += block_size) {
            const std::string contents = line.substr(block, block_size);
            for (size_t offset = 0; offset < contents.size(); offset += record_size) {
                std::string record = contents.substr(offset, record_size);
                const size_t end = record.find_last_not_of(' ');
                record.resize(end == std::string::npos ? 0 : end + 1);
                std::cout << record << '\n';
            }
        }
    }
    return input.eof() && std::cout ? EXIT_SUCCESS : EXIT_FAILURE;
}
