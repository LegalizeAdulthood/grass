#include "sdts-prototypes.h"
#include <cstdint>
#include <cstring>

int conv_bits(const char *field)
{
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(field);
    const std::uint32_t encoded =
        (static_cast<std::uint32_t>(bytes[0]) << 24) |
        (static_cast<std::uint32_t>(bytes[1]) << 16) |
        (static_cast<std::uint32_t>(bytes[2]) << 8) |
        bytes[3];
    std::int32_t decoded;
    std::memcpy(&decoded, &encoded, sizeof(decoded));
    return decoded;
}
