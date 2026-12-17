/*
  Angus Carr - APC - acarr@iname.com
  December 1999, for beta 6
    Coordinates of geo-coordinated files not used. It is currently using the
        "Database coordinate" system.

  December 1999. It's time for some version description. My changes went in for
    GRASS 5.0 beta5
    Added Autoswap code - now detects byte order of file and makes sure
        it is swapped when needed. This is not perfect code and will
        fail occasionally, so use the -a and -s flags too.
    Added -a flag to disable autoswap detection. Falls back on checking
        -DATT_386 from compile command line.
    Added -s flag to use non-default swap state.
    Added an acknowledgement of swapping or not swapping.
    Removed 7-band limit. Now deals with any number of bands (I think) up to 32766
        (signed 16 bit value in ERDAS header) or so...
        Uses dynamic memeory allocation to achieve this state.
    Better code commenting (I think, anyway).
    Made 16bit stuff work again (my goof).

  Remaining TODO's:
    Clean out the cruft. There is a lot of useless (and unused) code in here.
        If only for tidiness, it should be removed. I (APC) will remove it
        once the next point has happened...
    Testing, testing, testing.
  For what it is worth, the swapping code was originally written on a k6-2, running
    Slackware Linux 4.0. It was tested using homebrew files in arbitrary byte order.
    Some time soon, I will have to release i.out.erdas, if only for completeness.
*/




#include <array>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <numeric>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "erdas.h"
#include "gis.h"

namespace
{
using erdas::ByteOrder;
using erdas::Header;

struct Image
{
    std::ifstream file;
    Header header;
    ByteOrder order = ByteOrder::little;

    Image(const char *path, bool use_little_endian, bool force_big_endian, bool header_only)
        : file(path, std::ios::binary)
    {
        erdas::HeaderBytes bytes;
        if (!file.read(reinterpret_cast<char *>(bytes.data()), bytes.size()))
            throw std::runtime_error("Cannot read the ERDAS image header");
        file.seekg(0, std::ios::end);
        const std::streamoff length = file.tellg();
        if (length < static_cast<std::streamoff>(erdas::header_size))
            throw std::runtime_error("Cannot determine the ERDAS image length");

        if (force_big_endian)
            order = ByteOrder::big;
        header = erdas::decode(bytes, order);
        if (!use_little_endian && !force_big_endian && !valid(header, length, header_only))
        {
            order = ByteOrder::big;
            header = erdas::decode(bytes, order);
        }
        if (!valid(header, length, header_only))
            throw std::runtime_error("Invalid ERDAS header, byte order, or image length");
    }

    static bool valid(const Header &value, std::streamoff length, bool header_only)
    {
        try
        {
            const std::uint64_t data_length = erdas::data_size(value);
            if (header_only)
                return value.bands <= 2048 && value.columns <= 5000000 && value.rows <= 5000000;
            return data_length <= static_cast<std::uint64_t>(length) - erdas::header_size;
        }
        catch (const std::runtime_error &)
        {
            return false;
        }
    }
};

int positive_integer(const char *text, int maximum, const char *description)
{
    char *end = nullptr;
    const long value = std::strtol(text, &end, 10);
    if (end == text || *end || value < 1 || value > maximum)
        throw std::runtime_error(std::string("Invalid ") + description);
    return static_cast<int>(value);
}

struct Subwindow
{
    int row, column, rows, columns;
};

Cell_head region(const Header &header, Subwindow view, bool map_coordinates)
{
    Cell_head result{};
    result.rows = view.rows;
    result.cols = view.columns;
    if (header.map_type == 1 || map_coordinates)
    {
        /* ERDAS holds pixel centers, while a GRASS region holds edges. */
        if (!std::isfinite(header.center_x) || !std::isfinite(header.center_y) ||
            !std::isfinite(header.pixel_width) || !std::isfinite(header.pixel_height) ||
            header.pixel_width <= 0 || header.pixel_height <= 0)
            throw std::runtime_error("Invalid ERDAS map coordinates");
        result.proj = PROJECTION_OTHER;
        result.ns_res = header.pixel_height;
        result.ew_res = header.pixel_width;
        result.west = header.center_x + (view.column - 0.5) * result.ew_res;
        result.north = header.center_y - (view.row - 0.5) * result.ns_res;
        result.south = result.north - view.rows * result.ns_res;
        result.east = result.west + view.columns * result.ew_res;
    }
    else
    {
        /* Database coordinates use the origin and count recorded in the image. */
        result.ns_res = result.ew_res = 1;
        result.south = static_cast<double>(header.first_row) + view.row;
        result.north = result.south + view.rows;
        result.west = static_cast<double>(header.first_column) + view.column;
        result.east = result.west + view.columns;
    }
    return result;
}

struct Trailer
{
    std::array<unsigned char, 2048> header{};
    std::vector<std::array<char, 32>> labels;

    Trailer(const char *name, int classes) : labels(classes)
    {
        std::ifstream file(name, std::ios::binary);
        if (!file.read(reinterpret_cast<char *>(header.data()), header.size()))
            throw std::runtime_error("Cannot read the ERDAS trailer header");
        for (std::array<char, 32> &label : labels)
            if (!file.read(label.data(), label.size()))
                throw std::runtime_error("Cannot read the ERDAS trailer category labels");
    }

    static std::string label_text(const char *bytes, std::size_t length)
    {
        std::string label;
        for (std::size_t index = 0; index < length && bytes[index] && bytes[index] != '~'; index++)
            label.push_back(bytes[index]);
        G_strip(label.data());
        label.resize(std::char_traits<char>::length(label.c_str()));
        return label;
    }

    void save(char *map) const
    {
        /* The trailer stores green, red, and blue tables in that order. */
        Colors colors{};
        G_init_colors(&colors);
        for (int index = 0; index < 256; index++)
            G_set_color(index, header[384 + index], header[128 + index], header[640 + index], &colors);
        const int status = G_write_colors(map, G_mapset(), &colors);
        G_free_colors(&colors);
        if (status < 0)
            throw std::runtime_error("Cannot write the ERDAS color table");

        Categories categories{};
        std::string title = label_text(reinterpret_cast<const char *>(header.data() + 72), 44);
        G_init_cats(static_cast<CELL>(labels.size()), title.data(), &categories);
        for (std::size_t index = 0; index < labels.size(); index++)
        {
            std::string label = label_text(labels[index].data(), labels[index].size());
            G_set_cat(static_cast<CELL>(index), label.data(), &categories);
        }
        const int saved = G_write_cats(map, &categories);
        G_free_cats(&categories);
        if (saved < 0)
            throw std::runtime_error("Cannot write the ERDAS category labels");
    }
};

void image_row(Image &image, Subwindow view, int row, int band, std::vector<unsigned char> &bytes,
               std::vector<CELL> &cells)
{
    const Header &header = image.header;
    const std::uint64_t sample =
        ((static_cast<std::uint64_t>(view.row + row) * header.bands + band - 1) *
         header.columns) + view.column;
    std::uint64_t offset = sample;
    std::size_t count = view.columns;
    if (header.packing == erdas::Packing::words)
    {
        offset *= 2;
        count *= 2;
    }
    else if (header.packing == erdas::Packing::nibbles)
    {
        /* Low nibbles come first. Odd rows and bands can share a byte. */
        offset /= 2;
        count = (count + sample % 2 + 1) / 2;
    }

    image.file.seekg(static_cast<std::streamoff>(erdas::header_size + offset));
    if (!image.file.read(reinterpret_cast<char *>(bytes.data()), count))
        throw std::runtime_error("Cannot read the selected ERDAS band row");

    for (std::size_t column = 0; column < cells.size(); column++)
    {
        if (header.packing == erdas::Packing::words)
        {
            const int word = erdas::unsigned_word(bytes.data() + 2 * column, image.order);
            cells[column] = word < 32768 ? word : word - 65536;
        }
        else if (header.packing == erdas::Packing::nibbles)
        {
            const std::size_t nibble = column + sample % 2;
            cells[column] = (bytes[nibble / 2] >> ((nibble % 2) * 4)) & 15;
        }
        else
            cells[column] = bytes[column];
    }
}

void import_bands(Image &image, Subwindow view, const std::vector<int> &bands,
                  const std::string &prefix, const Trailer *trailer)
{
    std::vector<CELL> cells(view.columns);
    std::vector<unsigned char> bytes(2 * static_cast<std::size_t>(view.columns));
    for (int band : bands)
    {
        std::string name = prefix + "." + std::to_string(band);
        const int output = G_open_cell_new(name.data());
        if (output < 0)
            throw std::runtime_error("Cannot open GRASS raster " + name);
        try
        {
            for (int row = 0; row < view.rows; row++)
            {
                image_row(image, view, row, band, bytes, cells);
                if (G_put_raster_row(output, cells.data(), CELL_TYPE) < 0)
                    throw std::runtime_error("Cannot write raster row");
            }
        }
        catch (...)
        {
            G_unopen_cell(output);
            throw;
        }
        if (G_close_cell(output) < 0)
            throw std::runtime_error("Cannot close GRASS raster " + name);
        if (trailer)
            trailer->save(name.data());
    }
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Creates raster files from ERDAS files.";
    Flag *list = G_define_flag(), *manual = G_define_flag(), *swap = G_define_flag();
    Flag *coordinates = G_define_flag();
    list->key = 'l';
    list->description = "List the ERDAS header only";
    manual->key = 'a';
    manual->description = "Disable automatic byte order detection";
    swap->key = 's';
    swap->description = "Read big-endian image data";
    coordinates->key = 'm';
    coordinates->description = "Use the recorded map coordinates";

    Option *input = G_define_option(), *output = G_define_option(), *trailer = G_define_option();
    Option *selected = G_define_option(), *row = G_define_option(), *column = G_define_option();
    Option *rows = G_define_option(), *columns = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "ERDAS input file";
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Prefix for the output raster maps";
    trailer->key = "trailer";
    trailer->type = TYPE_STRING;
    trailer->description = "ERDAS trailer file";
    selected->key = "bands";
    selected->type = TYPE_INTEGER;
    selected->multiple = YES;
    selected->description = "One-based bands to extract";
    row->key = "srow";
    row->description = "Starting row";
    column->key = "scol";
    column->description = "Starting column";
    rows->key = "rows";
    rows->description = "Number of rows to extract";
    columns->key = "cols";
    columns->description = "Number of columns to extract";
    for (Option *option : {row, column, rows, columns})
        option->type = TYPE_INTEGER;

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        Image image(input->answer, manual->answer, swap->answer, list->answer);
        const Header &header = image.header;
        erdas::print(std::cerr, header);
        if (list->answer)
            return EXIT_SUCCESS;
        if (!output->answer || G_legal_filename(output->answer) < 0)
            throw std::runtime_error("Provide a valid output raster prefix");

        std::vector<int> bands;
        if (selected->answers)
        {
            std::set<int> used;
            for (char **answer = selected->answers; *answer; answer++)
            {
                const int band = positive_integer(*answer, header.bands, "band number");
                if (used.insert(band).second)
                    bands.push_back(band);
            }
        }
        else
        {
            bands.resize(header.bands);
            std::iota(bands.begin(), bands.end(), 1);
        }

        Subwindow view{};
        if (row->answer)
            view.row = positive_integer(row->answer, header.rows, "starting row") - 1;
        if (column->answer)
            view.column = positive_integer(column->answer, header.columns, "starting column") - 1;
        const int remaining_rows = header.rows - view.row;
        const int remaining_columns = header.columns - view.column;
        view.rows = rows->answer ? positive_integer(rows->answer, remaining_rows, "row count") : remaining_rows;
        view.columns = columns->answer ?
            positive_integer(columns->answer, remaining_columns, "column count") : remaining_columns;
        std::unique_ptr<Trailer> labels;
        if (trailer->answer)
            labels = std::make_unique<Trailer>(trailer->answer, header.classes);

        Cell_head window = region(header, view, coordinates->answer);
        if (G_set_window(&window) < 0 || G_put_window(&window) < 0)
            throw std::runtime_error("Cannot set the ERDAS raster window");
        import_bands(image, view, bands, output->answer, labels.get());
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
