#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
struct Pattern
{
    std::string name;
    std::streamoff offset = 0;
    std::size_t rows = 0, columns = 0, lines = 0;

    void write(std::ostream &index) const
    {
        if (!name.empty())
            index << name << ' ' << offset << ' ' << lines << ' ' << rows << ' ' << columns << '\n';
    }
};
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " patternfile\n";
        return EXIT_FAILURE;
    }

    /* The index stores byte offsets into the original pattern file. */
    std::ifstream input(argv[1], std::ios::binary);
    if (!input)
    {
        std::cerr << "Cannot read pattern file " << argv[1] << '\n';
        return EXIT_FAILURE;
    }
    const std::string filename = std::string(argv[1]) + ".index";
    std::ofstream index(filename);
    if (!index)
    {
        std::cerr << "Cannot create pattern index " << filename << '\n';
        return EXIT_FAILURE;
    }

    Pattern pattern;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        std::istringstream words(line);
        std::string key;
        words >> key;
        if (key == "defpat")
        {
            pattern.write(index);
            pattern = {};
            if (!(words >> pattern.name) || (pattern.offset = input.tellg()) < 0)
            {
                std::cerr << "Malformed pattern definition\n";
                return EXIT_FAILURE;
            }
        }
        else if (key == "end")
        {
            pattern.write(index);
            pattern = {};
        }
        else if (!pattern.name.empty())
        {
            pattern.lines++;
            std::string color;
            if (key == "color" && words >> color)
                continue;
            pattern.rows++;
            if (line.size() > pattern.columns)
                pattern.columns = line.size();
        }
    }
    pattern.write(index);
    index.close();
    return input.bad() || !index ? EXIT_FAILURE : EXIT_SUCCESS;
}
