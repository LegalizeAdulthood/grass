#ifndef GRASS_XDR_H
#define GRASS_XDR_H

#include <cstddef>
#include <cstdint>
#include <cstdio>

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

// Stream I/O uses the same scalar encodings as the buffer functions.
bool write_integer(std::FILE *stream, std::int32_t value);
bool read_integer(std::FILE *stream, std::int32_t &value);
bool write_float(std::FILE *stream, float value);
bool read_float(std::FILE *stream, float &value);
bool write_double(std::FILE *stream, double value);
bool read_double(std::FILE *stream, double &value);

// Opaque data includes four-byte alignment padding but no length prefix.
bool write_opaque(std::FILE *stream, const void *data, std::size_t size);
bool read_opaque(std::FILE *stream, void *data, std::size_t size);
}

#endif
