#ifndef GRASS_SPLINE_RASTER_SCRATCH_H
#define GRASS_SPLINE_RASTER_SCRATCH_H

#include <array>
#include <cstddef>
#include <cstdio>
#include <string>

enum class SplineRaster : std::size_t
{
    elevation, slope, aspect, profile, tangential, mean, count
};

class RasterScratch
{
public:
    using Outputs = std::array<const char *, static_cast<std::size_t>(SplineRaster::count)>;

    RasterScratch(int rows, int columns, const Outputs &names);

    RasterScratch(const RasterScratch &) = delete;
    RasterScratch &operator=(const RasterScratch &) = delete;

    FILE *get(SplineRaster raster) const;

private:
    struct TemporaryRaster
    {
        std::string path;
        FILE *stream = nullptr;

        ~TemporaryRaster();
    };

    std::array<TemporaryRaster, static_cast<std::size_t>(SplineRaster::count)> files_;
};

#endif
