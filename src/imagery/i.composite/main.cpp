#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "group_colors.h"

namespace
{
int ask_levels()
{
    char text[100];
    while (true)
    {
        fprintf(stderr, "How many color levels (number of colors = levels^3)? ");
        if (!fgets(text, sizeof(text), stdin))
            return 0;
        int levels;
        char extra;
        if (sscanf(text, "%d %c", &levels, &extra) != 1)
            continue;
        if (levels < 2 || levels > 256)
        {
            fprintf(stderr, "Choose a number of levels between 2 and 256\n");
            continue;
        }
        if (levels <= 10)
            return levels;

        snprintf(text, sizeof(text), "This will result in a color table with %d entries. Ok? ",
                 levels * levels * levels);
        if (G_yes(text, 0))
            return levels;
    }
}

void make_composite(ImageryColorSelection &selection, char *result, int levels)
{
    const std::array<Ref_Color *, 3> channels = selection.channels();
    const std::array<int, 3> weights{{levels * levels, levels, 1}};
    std::array<int, 3> inputs{{-1, -1, -1}};
    for (std::size_t index = 0; index < channels.size(); index++)
    {
        const Ref_Color &channel = *channels[index];
        if (channel.n >= 0)
        {
            Ref_Files &raster = selection.ref.file[channel.n];
            inputs[index] = G_open_cell_old(raster.name, raster.mapset);
            if (inputs[index] < 0 || !channel.table)
                G_fatal_error("Cannot read raster [%s] or its group color table", raster.name);
        }
    }

    const int output = G_open_cell_new(result);
    if (output < 0)
        G_fatal_error("Cannot create raster [%s]", result);
    const int rows = G_window_rows();
    const int columns = G_window_cols();
    std::vector<CELL> band(columns), pixels(columns);
    for (int row = 0; row < rows; row++)
    {
        G_percent(row, rows, 2);
        std::fill(pixels.begin(), pixels.end(), 1);
        for (std::size_t index = 0; index < channels.size(); index++)
        {
            if (inputs[index] < 0)
                continue;
            if (G_get_map_row(inputs[index], band.data(), row) < 0)
            {
                G_unopen_cell(output);
                G_fatal_error("Cannot read input raster row %d", row + 1);
            }
            const Ref_Color &channel = *channels[index];
            for (int column = 0; column < columns; column++)
            {
                const CELL value = band[column];
                if (value >= channel.min && value <= channel.max)
                {
                    const int level = std::min(levels - 1,
                                               channel.table[value - channel.min] * levels / 255);
                    pixels[column] += level * weights[index];
                }
            }
        }
        if (G_put_raster_row(output, pixels.data(), CELL_TYPE) < 0)
        {
            G_unopen_cell(output);
            G_fatal_error("Cannot write output raster row %d", row + 1);
        }
    }

    G_percent(rows, rows, 2);
    for (int input : inputs)
        if (input >= 0)
            G_close_cell(input);
    if (G_close_cell(output) < 0)
        G_fatal_error("Cannot finish composite raster [%s]", result);
}

void write_composite_colors(char *result, int levels)
{
    Colors colors{};
    G_init_colors(&colors);
    CELL value = 0;
    for (int red = 0; red < levels; red++)
        for (int green = 0; green < levels; green++)
            for (int blue = 0; blue < levels; blue++)
                G_set_color(++value, red * 256 / (levels - 1), green * 256 / (levels - 1),
                            blue * 256 / (levels - 1), &colors);
    const int status = G_write_colors(result, G_mapset(), &colors);
    G_free_colors(&colors);
    if (status < 0)
        G_fatal_error("Cannot save the composite color table");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    ImageryColorSelection selection;
    if (!selection.select())
        return EXIT_SUCCESS;
    if (I_read_group_colors(selection.group, &selection.ref) <= 0)
        G_fatal_error("No color assignment for the imagery group");

    /* Ask for the levels per color channel and the new composite raster. */
    const int levels = ask_levels();
    char result[1024];
    if (levels == 0 || !G_ask_cell_new("", result))
        return EXIT_SUCCESS;

    make_composite(selection, result, levels);
    write_composite_colors(result, levels);
    selection.add_output(result);
    return EXIT_SUCCESS;
}
