/* $Id$ */
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "erdas.h"
#include "gis.h"

namespace
{
struct OpenBands
{
    std::vector<int> files;

    ~OpenBands()
    {
        for (int file : files)
            G_close_cell(file);
    }

    void open(char **names)
    {
        if (!names)
            throw std::runtime_error("Provide at least one raster band");
        char any_mapset[] = "";
        for (; *names; names++)
        {
            char *mapset = G_find_cell2(*names, any_mapset);
            if (!mapset)
                throw std::runtime_error(std::string("Cannot find input raster ") + *names);
            const int file = G_open_cell_old(*names, mapset);
            if (file < 0)
                throw std::runtime_error(std::string("Cannot open input raster ") + *names);
            files.push_back(file);
        }
        if (files.empty() || files.size() > std::numeric_limits<std::int16_t>::max())
            throw std::runtime_error("Invalid number of ERDAS bands");
    }
};

erdas::Header make_header(std::size_t bands, bool words)
{
    Cell_head region{};
    G_get_set_window(&region);
    erdas::Header header;
    header.packing = words ? erdas::Packing::words : erdas::Packing::bytes;
    header.bands = static_cast<std::int16_t>(bands);
    header.columns = region.cols;
    header.rows = region.rows;

    /* Save the GRASS region as pixel centers and resolutions. */
    header.area = static_cast<float>(region.ew_res * region.ns_res);
    header.center_x = static_cast<float>(region.west + region.ew_res / 2);
    header.center_y = static_cast<float>(region.north - region.ns_res / 2);
    header.pixel_width = static_cast<float>(region.ew_res);
    header.pixel_height = static_cast<float>(region.ns_res);
    return header;
}

void write_erdas(const char *path, const erdas::Header &header, erdas::ByteOrder order,
                 const OpenBands &bands)
{
    erdas::data_size(header);
    const erdas::HeaderBytes bytes = erdas::encode(header, order);
    std::ofstream output(path, std::ios::binary);
    if (!output.write(reinterpret_cast<const char *>(bytes.data()), bytes.size()))
        throw std::runtime_error("Cannot write the ERDAS output header");

    /* Store each source row in band-interleaved-by-line order. */
    const bool words = header.packing == erdas::Packing::words;
    std::vector<CELL> cells(header.columns);
    std::vector<unsigned char> record(cells.size() * (words ? 2 : 1));
    for (int row = 0; row < header.rows; row++)
    {
        for (int file : bands.files)
        {
            if (G_get_map_row(file, cells.data(), row) < 0)
                throw std::runtime_error("Cannot read a source raster row");
            for (std::size_t column = 0; column < cells.size(); column++)
            {
                if (words)
                    erdas::put_word(record.data() + column * 2,
                                    static_cast<std::uint16_t>(cells[column]), order);
                else
                    record[column] = static_cast<unsigned char>(cells[column]);
            }
            if (!output.write(reinterpret_cast<const char *>(record.data()), record.size()))
                throw std::runtime_error("Cannot write ERDAS output data");
        }
    }
    output.close();
    if (!output)
        throw std::runtime_error("Cannot finish writing the ERDAS image");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Creates ERDAS files from raster files.";
    Flag *list = G_define_flag(), *words = G_define_flag(), *swap = G_define_flag();
    list->key = 'l';
    list->description = "List the ERDAS header only";
    words->key = 'b';
    words->description = "Output a 16-bit image (default 8-bit)";
    swap->key = 's';
    swap->description = "Write big-endian image data";

    Option *input = G_define_option(), *output = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->multiple = YES;
    input->gisprompt = "old,cell,raster";
    input->description = "Input raster layers";
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "ERDAS output file";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    try
    {
        OpenBands bands;
        bands.open(input->answers);
        const erdas::Header header = make_header(bands.files.size(), words->answer);
        erdas::print(std::cerr, header);
        if (list->answer)
            return EXIT_SUCCESS;
        if (!output->answer)
            throw std::runtime_error("Provide the output file name");

        const erdas::ByteOrder order = swap->answer ? erdas::ByteOrder::big : erdas::ByteOrder::little;
        write_erdas(output->answer, header, order, bands);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
