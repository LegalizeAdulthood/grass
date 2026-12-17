#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "gis.h"
#include "icon.h"

int read_icon(FILE *file, ICON *icon)
{
    if (fseek(file, 0L, SEEK_SET) != 0)
        return -1;

    /* Determine the grid dimensions, allowing tab stops and comments. */
    std::vector<std::string> lines;
    std::string line;
    std::size_t columns = 0;
    while (true)
    {
        int character;
        while ((character = fgetc(file)) != EOF && character != '\n')
            if (character != '\r')
                line.push_back(static_cast<char>(character));
        if (character == EOF && line.empty())
            break;
        if (line.empty() || line[0] != '#')
        {
            const std::size_t last = line.find_last_not_of(" \t");
            if (last != std::string::npos)
                line.resize(last + 1);
            std::string row;
            for (char value : line)
                if (value == '\t')
                    row.append(8 - row.size() % 8, ' ');
                else
                    row.push_back(value);
            if (row.size() > columns)
                columns = row.size();
            lines.push_back(std::move(row));
        }
        line.clear();
    }
    if (ferror(file) || columns >= std::numeric_limits<int>::max() ||
        lines.size() > std::numeric_limits<int>::max())
        return -1;

    /* Decode pixels and the optional explicit reference point. */
    ICON result{};
    result.nrows = static_cast<int>(lines.size());
    result.ncols = static_cast<int>(columns);
    result.yref = result.nrows / 2;
    result.xref = result.ncols / 2;
    if (result.nrows)
        result.map = static_cast<char **>(G_calloc(result.nrows, sizeof(char *)));
    for (int row = 0; row < result.nrows; row++)
    {
        result.map[row] = static_cast<char *>(G_calloc(columns + 1, 1));
        const std::string &characters = lines[row];
        for (std::size_t column = 0; column < characters.size(); column++)
        {
            const char value = characters[column];
            if (value == '+' || value == '.')
            {
                result.xref = static_cast<int>(column);
                result.yref = row;
            }
            result.map[row][column] = value != ' ' && value != '.';
        }
    }
    *icon = result;
    return 0;
}
