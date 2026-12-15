#include "grass_xdr.h"

#include <climits>
#include <cstring>
#include <limits>

static_assert(CHAR_BIT == 8 && sizeof(double) == grass_xdr::double_size &&
              std::numeric_limits<double>::is_iec559,
              "XDR double requires eight-bit bytes and IEEE binary64");
static_assert(sizeof(float) == grass_xdr::float_size &&
              std::numeric_limits<float>::is_iec559,
              "XDR float requires IEEE binary32");

namespace grass_xdr
{

// RFC 4506 stores the most significant byte first.
template <typename UInt>
static void encode_bits(unsigned char *bytes, UInt bits)
{
    for (std::size_t i = sizeof bits; i > 0; --i)
    {
        bytes[i - 1] = static_cast<unsigned char>(bits);
        bits >>= CHAR_BIT;
    }
}

template <typename UInt>
static UInt decode_bits(const unsigned char *bytes)
{
    UInt bits = 0;
    for (std::size_t i = 0; i < sizeof bits; ++i)
        bits = (bits << CHAR_BIT) | bytes[i];
    return bits;
}

void encode_integer(unsigned char *bytes, std::int32_t value)
{
    encode_bits(bytes, static_cast<std::uint32_t>(value));
}

std::int32_t decode_integer(const unsigned char *bytes)
{
    const std::uint32_t bits = decode_bits<std::uint32_t>(bytes);
    if (bits <= std::numeric_limits<std::int32_t>::max())
        return static_cast<std::int32_t>(bits);
    return static_cast<std::int32_t>(static_cast<std::int64_t>(bits) -
                                    (std::int64_t{1} << 32));
}

void encode_float(unsigned char *bytes, float value)
{
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    encode_bits(bytes, bits);
}

float decode_float(const unsigned char *bytes)
{
    const std::uint32_t bits = decode_bits<std::uint32_t>(bytes);
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

void encode_double(unsigned char *bytes, double value)
{
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    encode_bits(bytes, bits);
}

double decode_double(const unsigned char *bytes)
{
    const std::uint64_t bits = decode_bits<std::uint64_t>(bytes);
    double value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

}
