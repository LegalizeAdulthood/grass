#pragma once

#include <array>
#include <filesystem>
#include <functional>
#include <string>

#include "Vect.h"

using VectorCoordinates = std::function<bool(double &x, double &y)>;

class VectorCoordinateOutput
{
public:
    explicit VectorCoordinateOutput(const std::string &output_name);
    ~VectorCoordinateOutput();

    VectorCoordinateOutput(const VectorCoordinateOutput &) = delete;
    VectorCoordinateOutput &operator=(const VectorCoordinateOutput &) = delete;

    dig_head prepare(Map_info &source, const std::filesystem::path &source_mapset,
                     const std::string &input_name, dig_head header,
                     const VectorCoordinates &transform);
    const std::string &staged_name() const { return staging; }
    void publish();

private:
    inline static constexpr std::array<const char *, 3> elements = {"dig_att", "dig_cats", "dig"};
    std::filesystem::path mapset;
    std::string destination;
    std::string staging;
    std::array<bool, elements.size()> published = {};
    bool complete = false;
};
