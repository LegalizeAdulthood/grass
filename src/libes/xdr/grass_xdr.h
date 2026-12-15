#ifndef GRASS_XDR_H
#define GRASS_XDR_H

#include <cstddef>

namespace grass_xdr
{
inline constexpr std::size_t double_size = 8;

// Each buffer holds at least double_size bytes.
void encode_double(unsigned char *bytes, double value);
double decode_double(const unsigned char *bytes);
}

#endif
