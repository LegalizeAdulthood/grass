#include "erdas.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace erdas
{
namespace
{
/*
 * ERDAS 7.4 LAN files begin with a 128-byte header, followed by image
 * samples in band-interleaved-by-line order. Header positions are file
 * offsets and do not depend on host integer width or struct alignment.
 */
constexpr char magic[] = "HEAD74";
constexpr std::size_t packing_offset = 6, bands_offset = 8;
constexpr std::size_t columns_offset = 16, rows_offset = 20;
constexpr std::size_t column_offset = 24, row_offset = 28;
constexpr std::size_t map_offset = 88, classes_offset = 90, units_offset = 106;
constexpr std::size_t area_offset = 108, x_offset = 112, y_offset = 116;
constexpr std::size_t width_offset = 120, height_offset = 124;

std::uint32_t get_integer(const unsigned char *source, std::size_t count, ByteOrder order)
{
    std::uint32_t value = 0;
    for (std::size_t index = 0; index < count; index++)
    {
        const std::size_t byte = order == ByteOrder::little ? count - 1 - index : index;
        value = (value << 8) | source[byte];
    }
    return value;
}

void put_integer(unsigned char *destination, std::size_t count, std::uint32_t value,
                 ByteOrder order)
{
    for (std::size_t index = 0; index < count; index++)
    {
        const std::size_t byte = order == ByteOrder::little ? index : count - 1 - index;
        destination[byte] = static_cast<unsigned char>(value & 255);
        value >>= 8;
    }
}

std::int16_t get_short(const HeaderBytes &bytes, std::size_t offset, ByteOrder order)
{
    const std::uint16_t value = unsigned_word(bytes.data() + offset, order);
    return static_cast<std::int16_t>(value < 0x8000 ? value : value - 0x10000);
}

std::int32_t get_long(const HeaderBytes &bytes, std::size_t offset, ByteOrder order)
{
    const std::uint32_t value = get_integer(bytes.data() + offset, 4, order);
    return static_cast<std::int32_t>(value < 0x80000000 ? value :
                                     static_cast<std::int64_t>(value) - 0x100000000);
}

float get_float(const HeaderBytes &bytes, std::size_t offset, ByteOrder order)
{
    static_assert(sizeof(float) == sizeof(std::uint32_t) && std::numeric_limits<float>::is_iec559,
                  "ERDAS headers require IEEE 32-bit floating point");
    const std::uint32_t bits = get_integer(bytes.data() + offset, 4, order);
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

void put_float(HeaderBytes &bytes, std::size_t offset, float value, ByteOrder order)
{
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    put_integer(bytes.data() + offset, 4, bits, order);
}
}

std::uint16_t unsigned_word(const unsigned char *source, ByteOrder order)
{
    return static_cast<std::uint16_t>(get_integer(source, 2, order));
}

void put_word(unsigned char *destination, std::uint16_t value, ByteOrder order)
{
    put_integer(destination, 2, value, order);
}

Header decode(const HeaderBytes &bytes, ByteOrder order)
{
    if (!std::equal(magic, magic + 6, bytes.begin()))
        throw std::runtime_error("Expected an ERDAS HEAD74 image");
    Header header;
    header.packing = static_cast<Packing>(get_short(bytes, packing_offset, order));
    header.bands = get_short(bytes, bands_offset, order);
    header.columns = get_long(bytes, columns_offset, order);
    header.rows = get_long(bytes, rows_offset, order);
    header.first_column = get_long(bytes, column_offset, order);
    header.first_row = get_long(bytes, row_offset, order);
    header.map_type = get_short(bytes, map_offset, order);
    header.classes = get_short(bytes, classes_offset, order);
    header.area_units = get_short(bytes, units_offset, order);
    header.area = get_float(bytes, area_offset, order);
    header.center_x = get_float(bytes, x_offset, order);
    header.center_y = get_float(bytes, y_offset, order);
    header.pixel_width = get_float(bytes, width_offset, order);
    header.pixel_height = get_float(bytes, height_offset, order);
    return header;
}

HeaderBytes encode(const Header &header, ByteOrder order)
{
    HeaderBytes bytes{};
    std::copy_n(magic, 6, bytes.begin());
    put_word(bytes.data() + packing_offset, static_cast<std::uint16_t>(header.packing), order);
    put_word(bytes.data() + bands_offset, static_cast<std::uint16_t>(header.bands), order);
    put_integer(bytes.data() + columns_offset, 4, header.columns, order);
    put_integer(bytes.data() + rows_offset, 4, header.rows, order);
    put_integer(bytes.data() + column_offset, 4, header.first_column, order);
    put_integer(bytes.data() + row_offset, 4, header.first_row, order);
    put_word(bytes.data() + map_offset, static_cast<std::uint16_t>(header.map_type), order);
    put_word(bytes.data() + classes_offset, static_cast<std::uint16_t>(header.classes), order);
    put_word(bytes.data() + units_offset, static_cast<std::uint16_t>(header.area_units), order);
    put_float(bytes, area_offset, header.area, order);
    put_float(bytes, x_offset, header.center_x, order);
    put_float(bytes, y_offset, header.center_y, order);
    put_float(bytes, width_offset, header.pixel_width, order);
    put_float(bytes, height_offset, header.pixel_height, order);
    return bytes;
}

std::uint64_t data_size(const Header &header)
{
    if (header.rows < 1 || header.columns < 1 || header.bands < 1 || header.classes < 0)
        throw std::runtime_error("Invalid ERDAS image dimensions");
    const std::uint64_t line = static_cast<std::uint64_t>(header.columns) * header.bands;
    if (line > std::numeric_limits<std::uint64_t>::max() /
               static_cast<std::uint64_t>(header.rows) / 2)
        throw std::runtime_error("ERDAS image is too large");
    const std::uint64_t samples = line * header.rows;
    switch (header.packing)
    {
    case Packing::nibbles: return (samples + 1) / 2;
    case Packing::bytes: return samples;
    case Packing::words: return samples * 2;
    }
    throw std::runtime_error("Unsupported ERDAS packing");
}

void print(std::ostream &stream, const Header &header)
{
    stream << magic << '\n'
           << "pack type: " << static_cast<int>(header.packing) << '\n'
           << "number bands: " << header.bands << '\n'
           << "number cols,rows: " << header.columns << ", " << header.rows << '\n'
           << "starting coordinate: " << header.first_column << ", " << header.first_row << '\n'
           << "map type: " << header.map_type << '\n'
           << "number classes: " << header.classes << '\n'
           << "area: " << header.area << " (units " << header.area_units << ")\n"
           << "map coordinate: " << header.center_x << ", " << header.center_y << '\n'
           << "pixel size: " << header.pixel_width << ", " << header.pixel_height << '\n';
}
}
