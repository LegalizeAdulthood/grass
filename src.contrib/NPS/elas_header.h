#ifndef GRASS_ELAS_HEADER_H
#define GRASS_ELAS_HEADER_H

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <thread>

struct ElasHeader
{
    std::int32_t nbih, nbpr, il, ll, ie, le, nc, hri4321;
    char y_grid_desc[4];
    std::int32_t y_offset;
    char x_grid_desc[4];
    std::int32_t x_offset;
    float y_spot_size, x_spot_size, matrix[4];
    std::int32_t ih19, ih20;
    char not_used_21[4], not_used_22[4];
    std::int32_t labl;
    char head[4], comments[96][4];
    std::uint16_t color_table[256];
    char not_used_249_256[32];
};

static_assert(sizeof(float) == 4 && sizeof(ElasHeader) == 1024);

template <typename T>
inline void reverse_elas_field(T &value)
{
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    std::reverse(bytes, bytes + sizeof(value));
}

inline void reverse_elas_header(ElasHeader &header)
{
    for (std::int32_t *value : {
        &header.nbih, &header.nbpr, &header.il, &header.ll, &header.ie,
        &header.le, &header.nc, &header.hri4321, &header.y_offset,
        &header.x_offset, &header.ih19, &header.ih20, &header.labl})
        reverse_elas_field(*value);
    reverse_elas_field(header.y_spot_size);
    reverse_elas_field(header.x_spot_size);
    for (float &value : header.matrix)
        reverse_elas_field(value);
    for (std::uint16_t &value : header.color_table)
        reverse_elas_field(value);
}

inline void elas_pause(int seconds)
{
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

#endif
