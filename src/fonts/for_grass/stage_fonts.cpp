#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
namespace fs = std::filesystem;

struct Glyph
{
    std::string x, y;
};

using Glyphs = std::map<int, Glyph>;

void trim_carriage_return(std::string &line)
{
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
}

int decimal(const std::string &text)
{
    char *end = nullptr;
    const long number = std::strtol(text.c_str(), &end, 10);
    if (end == text.c_str() || *end || number < 0 || number > 99999)
        throw std::runtime_error("Invalid glyph number or vector count");
    return static_cast<int>(number);
}

void load_glyphs(const fs::path &file, Glyphs &glyphs)
{
    std::ifstream source(file);
    if (!source)
        throw std::runtime_error("Cannot open " + file.string());
    std::string line;
    while (std::getline(source, line))
    {
        trim_carriage_return(line);
        if (line.empty())
            continue;
        if (line.size() < 8)
            throw std::runtime_error("Truncated glyph header in " + file.string());

        /* The Hershey records begin with a five-column ID and three-column count. */
        const int number = decimal(line.substr(0, 5));
        const int vectors = decimal(line.substr(5, 3));
        std::string pairs = line.substr(8);
        while (pairs.size() < static_cast<std::size_t>(2 * vectors) && std::getline(source, line))
        {
            trim_carriage_return(line);
            pairs += line;
        }
        if (pairs.size() != static_cast<std::size_t>(2 * vectors))
            throw std::runtime_error("Invalid Hershey vector record in " + file.string());

        Glyph &glyph = glyphs[number];
        for (int index = 0; index < vectors; index++)
        {
            glyph.x.push_back(pairs[2 * index]);
            glyph.y.push_back(pairs[2 * index + 1]);
        }
    }
}

std::vector<int> load_map(const fs::path &file)
{
    std::ifstream source(file);
    if (!source)
        throw std::runtime_error("Cannot open " + file.string());
    std::vector<int> glyphs;
    std::string token;
    while (source >> token)
    {
        const std::size_t separator = token.find('-');
        if (separator == std::string::npos)
            glyphs.push_back(decimal(token));
        else
        {
            const int first = decimal(token.substr(0, separator));
            const int last = decimal(token.substr(separator + 1));
            for (int glyph = first; glyph <= last; glyph++)
                glyphs.push_back(glyph);
        }
    }
    return glyphs;
}

long position(std::ostream &output)
{
    const std::streamoff offset = output.tellp();
    if (offset < 0 || offset > std::numeric_limits<long>::max())
        throw std::runtime_error("Invalid stroke font byte offset");
    return static_cast<long>(offset);
}

template<typename Value>
void write_value(std::ostream &output, const Value &value)
{
    output.write(reinterpret_cast<const char *>(&value), sizeof(value));
}

void write_font(const fs::path &path, const std::vector<int> &mapping, const Glyphs &glyphs)
{
    if (mapping.size() < 94)
        throw std::runtime_error("Incomplete stroke font map for " + path.string());
    std::ofstream output(path, std::ios::binary);
    if (!output)
        throw std::runtime_error("Cannot write " + path.string());

    /* The legacy reader uses machine-sized longs for the font index. */
    std::vector<long> index(mapping.size());
    const long zero = 0;
    write_value(output, zero);
    for (std::size_t slot = 0; slot < mapping.size(); slot++)
    {
        const Glyph &glyph = glyphs.at(mapping[slot]);
        index[slot] = position(output);
        const int vectors = static_cast<int>(glyph.x.size());
        write_value(output, vectors);
        output.write(glyph.x.data(), vectors);
        output.write(glyph.y.data(), vectors);
    }
    const long offset = position(output);
    const long count = static_cast<long>(index.size());
    write_value(output, count);
    output.write(reinterpret_cast<const char *>(index.data()), count * sizeof(long));
    output.seekp(0);
    write_value(output, offset);
    output.close();
    if (!output)
        throw std::runtime_error("Cannot finish " + path.string());
}
}

int main(int argc, char **argv)
{
    if (argc < 4)
    {
        fprintf(stderr, "Usage: %s font-source output-directory map-file...\n", argv[0]);
        return EXIT_FAILURE;
    }
    try
    {
        const fs::path directory = argv[1], output = argv[2];
        Glyphs glyphs;
        for (int index = 1; index <= 4; index++)
            load_glyphs(directory / ("hersh.oc" + std::to_string(index)), glyphs);
        fs::create_directories(output);
        for (int index = 3; index < argc; index++)
        {
            const fs::path map = argv[index];
            write_font(output / map.stem(), load_map(map), glyphs);
        }
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        fprintf(stderr, "%s\n", error.what());
        return EXIT_FAILURE;
    }
}
