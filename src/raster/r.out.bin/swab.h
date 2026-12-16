#include <cstdint>

using int8 = std::int8_t;
using uint8 = std::uint8_t;
using int16 = std::int16_t;
using uint16 = std::uint16_t;
using int32 = std::int32_t;
using uint32 = std::uint32_t;

void TIFFSwabShort(uint16 *value);
void TIFFSwabLong(uint32 *value);
void TIFFSwabDouble(double *value);
void TIFFSwabArrayOfShort(uint16 *values, unsigned long count);
void TIFFSwabArrayOfLong(uint32 *values, unsigned long count);
void TIFFSwabArrayOfDouble(double *values, unsigned long count);
void TIFFReverseBits(unsigned char *bytes, unsigned long count);
const unsigned char *TIFFGetBitRevTable(int reversed);
