/*
** Code Compiled by Dave Gerdes  Summer 1990
** US Army Construction Engineering Research Lab
**
**
**  Shell code came from Michael Shapiro's i.cluster program.
**
**  Quantization code came from several places, as I follow it:
**
**    I got it from the PD ray tracer:  VORT
**    where it came from the tiff distrubution
**    which got it from Paul Heckbert's
**      "Color Image Quantization for Frame Buffer Display",
**	  Siggraph '82 proceedings, pp. 297-307
**
**
**  So the only credit I can take is for putting the pieces together.
*/


#include <array>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "group_colors.h"
#include "median.h"

namespace
{
std::size_t palette_limit()
{
    const char *setting = std::getenv("CMAP_SIZE");
    if (!setting)
        return imagery::max_palette_colors;
    char *end = nullptr;
    const long limit = std::strtol(setting, &end, 10);
    if (end == setting || *end || limit < 1 || limit > imagery::max_palette_colors)
        G_fatal_error("CMAP_SIZE must be an integer between 1 and %d", imagery::max_palette_colors);
    return static_cast<std::size_t>(limit);
}

class ImageBands
{
public:
    explicit ImageBands(ImageryColorSelection &selection)
        : rows_(G_window_rows()), columns_(G_window_cols())
    {
        const std::array<Ref_Color *, 3> colors = selection.channels();
        for (std::size_t channel = 0; channel < colors.size(); channel++)
        {
            buffers_[channel].resize(columns_);
            if (colors[channel]->n < 0)
                continue;
            Ref_Files &raster = selection.ref.file[colors[channel]->n];
            Range range{};
            if (G_read_range(raster.name, raster.mapset, &range) < 0)
                G_fatal_error("Cannot read range for raster [%s]", raster.name);
            if (range.min < 0 || range.max > 255)
                G_fatal_error("Raster [%s] must have sample values between 0 and 255", raster.name);
            files_[channel] = G_open_cell_old(raster.name, raster.mapset);
            if (files_[channel] < 0)
                G_fatal_error("Cannot open raster [%s]", raster.name);
        }
    }

    ~ImageBands()
    {
        for (int input : files_)
            if (input >= 0)
                G_close_cell(input);
    }

    ImageBands(const ImageBands &) = delete;
    ImageBands &operator=(const ImageBands &) = delete;

    int rows() const { return rows_; }
    int columns() const { return columns_; }

    bool read_row(int row)
    {
        for (std::size_t channel = 0; channel < files_.size(); channel++)
            if (files_[channel] >= 0 &&
                G_get_map_row(files_[channel], buffers_[channel].data(), row) < 0)
                return false;
        return true;
    }

    int bin(int column) const
    {
        return imagery::color_bin({{buffers_[0][column], buffers_[1][column], buffers_[2][column]}});
    }

private:
    int rows_;
    int columns_;
    std::array<int, 3> files_{{-1, -1, -1}};
    std::array<std::vector<CELL>, 3> buffers_;
};

imagery::QuantizedColors read_palette(ImageBands &bands, std::size_t limit)
{
    std::vector<std::uint64_t> histogram(imagery::color_bin_count);
    for (int row = 0; row < bands.rows(); row++)
    {
        if (!bands.read_row(row))
            G_fatal_error("Cannot read input raster row %d", row + 1);
        for (int column = 0; column < bands.columns(); column++)
            histogram[bands.bin(column)]++;
    }

    imagery::QuantizedColors colors = imagery::median_cut(histogram, limit);
    if (colors.palette.empty())
        G_fatal_error("The current region has no samples for quantization");
    return colors;
}

void write_indexed_map(ImageBands &bands, char *result, const imagery::QuantizedColors &colors)
{
    const int output = G_open_cell_new(result);
    if (output < 0)
        G_fatal_error("Cannot create raster [%s]", result);
    std::vector<CELL> scanline(bands.columns());
    for (int row = 0; row < bands.rows(); row++)
    {
        if (!bands.read_row(row))
        {
            G_unopen_cell(output);
            G_fatal_error("Cannot read input raster row %d", row + 1);
        }
        for (int column = 0; column < bands.columns(); column++)
            scanline[column] = colors.index[bands.bin(column)];
        if (G_put_raster_row(output, scanline.data(), CELL_TYPE) < 0)
        {
            G_unopen_cell(output);
            G_fatal_error("Cannot write indexed raster row %d", row + 1);
        }
    }
    if (G_close_cell(output) < 0)
        G_fatal_error("Cannot finish indexed raster [%s]", result);

    Colors palette{};
    G_init_colors(&palette);
    for (std::size_t index = 0; index < colors.palette.size(); index++)
    {
        const imagery::Rgb &rgb = colors.palette[index];
        G_set_color(static_cast<CELL>(index), rgb[0], rgb[1], rgb[2], &palette);
    }
    const int status = G_write_colors(result, G_mapset(), &palette);
    G_free_colors(&palette);
    if (status < 0)
        G_fatal_error("Cannot save indexed raster palette");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    ImageryColorSelection selection;
    if (!selection.select())
        return EXIT_SUCCESS;
    if (selection.ref.red.n < 0 && selection.ref.grn.n < 0 && selection.ref.blu.n < 0)
        G_fatal_error("No color assignment for the imagery group");

    char result[1024];
    if (!G_ask_cell_new("", result))
        return EXIT_SUCCESS;
    ImageBands bands(selection);
    const imagery::QuantizedColors colors = read_palette(bands, palette_limit());
    write_indexed_map(bands, result, colors);
    selection.add_output(result);
    return EXIT_SUCCESS;
}
