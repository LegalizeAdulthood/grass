#include "grass_xdr.h"

#include <climits>
#include <cstdint>
#include <cstring>
#include <limits>

static_assert(CHAR_BIT == 8 && sizeof(double) == grass_xdr::double_size &&
              std::numeric_limits<double>::is_iec559,
              "XDR double requires eight-bit bytes and IEEE binary64");

namespace grass_xdr
{

// RFC 4506 section 4.7 stores the most significant byte first.
void encode_double(unsigned char *bytes, double value)
{
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    for (std::size_t i = double_size; i > 0; --i)
    {
        bytes[i - 1] = static_cast<unsigned char>(bits);
        bits >>= CHAR_BIT;
    }
}

double decode_double(const unsigned char *bytes)
{
    std::uint64_t bits = 0;
    for (std::size_t i = 0; i < double_size; ++i)
        bits = (bits << CHAR_BIT) | bytes[i];

    double value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

}
