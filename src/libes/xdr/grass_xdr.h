#ifndef GRASS_XDR_H
#define GRASS_XDR_H

#include <cstddef>
#include <cstdint>

namespace grass_xdr
{
inline constexpr std::size_t integer_size = 4;
inline constexpr std::size_t float_size = 4;
inline constexpr std::size_t double_size = 8;

// The buffers hold the corresponding fixed-width XDR representation.
void encode_integer(unsigned char *bytes, std::int32_t value);
std::int32_t decode_integer(const unsigned char *bytes);
void encode_float(unsigned char *bytes, float value);
float decode_float(const unsigned char *bytes);
void encode_double(unsigned char *bytes, double value);
double decode_double(const unsigned char *bytes);
}

#endif
