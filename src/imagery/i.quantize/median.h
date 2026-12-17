#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace imagery
{
using Rgb = std::array<int, 3>;
constexpr std::size_t color_bin_count = 32 * 32 * 32;
constexpr int max_palette_colors = 256;

int color_bin(const Rgb &color);

struct QuantizedColors
{
    std::vector<Rgb> palette;
    std::vector<unsigned char> index;
};

QuantizedColors median_cut(const std::vector<std::uint64_t> &histogram,
                           std::size_t max_colors);
}
