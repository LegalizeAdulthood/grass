#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>

#include "gis.h"
#include "Paintlib.h"

namespace
{
struct Chart
{
    int pixels = 0;
    int size = 0;
    int spacing = 0;
    int blocks = 0;
    int text_spacing = 0;
    int fudge = 0;
    unsigned char white = 0;
    unsigned char black = 0;
};

int gap(const Chart &chart, int column)
{
    return chart.spacing + ((chart.fudge > 0 && column % chart.fudge) ? 1 : 0);
}

void strip(const Chart &chart, int start, int count, bool outline)
{
    Prle_begin();
    int left = chart.pixels;
    for (int column = 0; column < count; column++)
    {
        if (outline)
            Prle(chart.black, chart.size);
        else
        {
            Prle(chart.black, 1);
            Prle(static_cast<unsigned char>(start + column), chart.size - 2);
            Prle(chart.black, 1);
        }
        const int space = gap(chart, column);
        Prle(chart.white, space);
        left -= chart.size + space;
    }
    Prle(chart.white, left);
    Prle_end();
}

int render(const Chart &chart, int colors)
{
    if (chart.pixels <= 0 || chart.size < 2 || chart.blocks < 1 ||
        chart.spacing < 0 || chart.text_spacing < 0 ||
        chart.spacing >= chart.pixels || chart.text_spacing > chart.pixels)
        return EXIT_FAILURE;

    const int blocks = std::min(chart.blocks, colors);
    std::int64_t width = 0;
    for (int column = 0; column < blocks; column++)
        width += static_cast<std::int64_t>(chart.size) + gap(chart, column);
    const int rows = (colors - 1) / blocks + 1;
    const std::int64_t height = static_cast<std::int64_t>(rows) * chart.size + 1;
    if (width > chart.pixels || height > std::numeric_limits<int>::max())
        return EXIT_FAILURE;

    Praster();
    Ppictsize(static_cast<int>(height), chart.pixels);
    for (int start = 0; start < colors; start += blocks)
    {
        const int count = std::min(colors - start, blocks);
        Praster();

        /* Draw block outlines above and below the color swatches. */
        strip(chart, start, count, true);
        for (int line = 0; line < chart.size - 2; line++)
            strip(chart, start, count, false);
        strip(chart, start, count, true);

        /* Add the numbers below the blocks. */
        Palpha();
        std::string labels;
        for (int column = 0; column < count; column++)
        {
            char number[16];
            snprintf(number, sizeof(number), "%3d", start + column);
            labels += number;
            labels.append(chart.text_spacing, ' ');
        }
        Ptext(labels.data());
    }
    Praster();
    Prle_begin();
    Prle(chart.white, chart.pixels);
    Prle_end();
    return EXIT_SUCCESS;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Prints a color chart for the selected painter.";
    if (argc > 1 && G_parser(argc, argv))
        return EXIT_FAILURE;

    Pconnect();
    Plock();
    Popen();
    const int colors = std::min(256, Pncolors());
    int status = EXIT_SUCCESS;
    if (colors > 0)
    {
        Chart chart;
        chart.white = static_cast<unsigned char>(Pcolornum(1.0, 1.0, 1.0));
        chart.black = static_cast<unsigned char>(Pcolornum(0.0, 0.0, 0.0));
        int fixed_rows = 0;
        Pnpixels(&fixed_rows, &chart.pixels);
        if (fixed_rows)
        {
            G_warning("The selected painter requires a fixed chart height");
            status = EXIT_FAILURE;
        }
        else
        {
            chart.size = Pblocksize();
            chart.spacing = Pblockspace();
            chart.blocks = Pnblocks();
            chart.text_spacing = Ptextspace();
            chart.fudge = Ptextfudge();
            status = render(chart, colors);
            if (status != EXIT_SUCCESS)
                G_warning("Invalid color chart dimensions from the selected painter");
        }
    }
    Pclose();
    Pdisconnect();
    return status;
}
