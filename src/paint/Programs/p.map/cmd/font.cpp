#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "gis.h"

namespace
{
constexpr const char *standard_font = "romans";
std::vector<char> font;
std::vector<long> offsets;
std::string selected;

std::filesystem::path font_directory()
{
    return std::filesystem::path(G_gisbase()) / "fonts";
}
}

int check_font(const char *name)
{
    if (strcmp(name, "standard") == 0)
        name = standard_font;
    const std::filesystem::path path = font_directory() / name;
    std::error_code error;
    if (!std::filesystem::is_regular_file(path, error))
        return 0;
    return std::ifstream(path, std::ios::binary) ? 1 : -1;
}

int select_font(const char *name)
{
    if (strcmp(name, "standard") == 0)
        name = standard_font;
    if (selected == name)
        return 1;

    /* Load the stroke data and index written by the font generator. */
    const std::filesystem::path path = font_directory() / name;
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const std::streamoff size = file.tellg();
    file.seekg(0);
    long offset = 0;
    if (!file.read(reinterpret_cast<char *>(&offset), sizeof(offset)) ||
        offset < static_cast<long>(sizeof(offset)) || offset > size - static_cast<long>(sizeof(long)))
        G_fatal_error("Invalid stroke font [%s]", name);

    std::vector<char> data(offset);
    file.seekg(0);
    if (!file.read(data.data(), data.size()))
        G_fatal_error("Cannot read stroke data for [%s]", name);
    long count = 0;
    if (!file.read(reinterpret_cast<char *>(&count), sizeof(count)) ||
        count < 94 || count > (size - offset - static_cast<long>(sizeof(count))) / static_cast<long>(sizeof(long)))
        G_fatal_error("Invalid stroke font index [%s]", name);
    std::vector<long> index(count);
    if (!file.read(reinterpret_cast<char *>(index.data()), count * sizeof(long)))
        G_fatal_error("Cannot read stroke font index [%s]", name);

    font.swap(data);
    offsets.swap(index);
    selected = name;
    return 0;
}

int select_standard_font(void)
{
    select_font(standard_font);
    return 0;
}

int list_fonts(void)
{
    std::error_code error;
    std::filesystem::directory_iterator current(font_directory(), error), end;
    std::vector<std::string> names;
    for (; current != end; current.increment(error))
        if (current->is_regular_file(error))
            names.push_back(current->path().filename().string());
    std::sort(names.begin(), names.end());
    for (const std::string &name : names)
        fprintf(stdout, "%s\n", name.c_str());
    return 0;
}

int get_font_char(int character, int *count, char **x, char **y)
{
    /* A space has no strokes and uses a fixed horizontal advance. */
    static char space_x[] = {0, 92}, space_y[] = {0, 0};
    if (font.empty())
        G_fatal_error("No paint stroke font is selected");
    if (character == ' ' || character == '\t')
    {
        *count = 0;
        *x = space_x;
        *y = space_y;
        return 1;
    }

    if (character < 041 || character > 0175)
        character = '?';
    const long offset = offsets[character - 040];
    const long limit = static_cast<long>(font.size());
    if (offset < static_cast<long>(sizeof(long)) || offset > limit - static_cast<long>(sizeof(int)))
        G_fatal_error("Missing character in stroke font [%s]", selected.c_str());

    /* The record describing a glyph need not be aligned as an integer. */
    char *start = font.data() + offset;
    memcpy(count, start, sizeof(*count));
    if (*count < 1 || *count > (limit - offset - static_cast<long>(sizeof(int))) / 2)
        G_fatal_error("Invalid glyph in stroke font [%s]", selected.c_str());
    *x = start + sizeof(*count);
    *y = *x + *count;
    return 0;
}
