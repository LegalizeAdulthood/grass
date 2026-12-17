#pragma once

#include <array>
#include <cstdint>
#include <iosfwd>

namespace erdas
{
enum class ByteOrder { little, big };
enum class Packing : std::int16_t { bytes = 0, nibbles = 1, words = 2 };

struct Header
{
    Packing packing = Packing::bytes;
    std::int16_t bands = 0;
    std::int32_t columns = 0, rows = 0;
    std::int32_t first_column = 0, first_row = 0;
    std::int16_t map_type = 0, classes = 0, area_units = 0;
    float area = 0, center_x = 0, center_y = 0, pixel_width = 0, pixel_height = 0;
};

constexpr std::size_t header_size = 128;
using HeaderBytes = std::array<unsigned char, header_size>;

Header decode(const HeaderBytes &bytes, ByteOrder order);
HeaderBytes encode(const Header &header, ByteOrder order);
std::uint64_t data_size(const Header &header);
void print(std::ostream &stream, const Header &header);
std::uint16_t unsigned_word(const unsigned char *source, ByteOrder order);
void put_word(unsigned char *destination, std::uint16_t value, ByteOrder order);
}
