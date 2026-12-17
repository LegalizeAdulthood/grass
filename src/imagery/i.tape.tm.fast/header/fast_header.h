#pragma once

#include <array>
#include <vector>

#include "imagery.h"

namespace tm_fast
{
constexpr int header_length = 1536;
constexpr int max_bands = 7;
using HeaderRecord = std::array<char, header_length>;

struct Header
{
    int columns = 0;
    int rows = 0;
    int volume = 1;
    int volumes = 1;
    int record_bytes = 0;
    int blocking = 0;
    std::vector<int> bands;
    Tape_Info info{};
};

Header read_header(int tape);
Header decode_header(const HeaderRecord &record);
}
