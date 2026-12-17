#include "raster_scratch.h"

#include <memory>
#include <stdexcept>
#include <vector>

#include "gis.h"

RasterScratch::TemporaryRaster::~TemporaryRaster()
{
    if (stream)
        std::fclose(stream);
    if (!path.empty())
        std::remove(path.c_str());
}

RasterScratch::RasterScratch(int rows, int columns, const Outputs &names)
{
    if (rows <= 0 || columns <= 0)
        throw std::invalid_argument("Spline raster scratch dimensions must be positive");

    // The spline routines write raw floating-point rows at random offsets.
    // Initialize each selected output in binary mode on every host.
    const std::vector<FCELL> zeroes(static_cast<std::size_t>(columns));
    for (std::size_t index = 0; index < names.size(); ++index)
    {
        if (!names[index])
            continue;
        TemporaryRaster &file = files_[index];
        const std::unique_ptr<char, decltype(&G_free)> path(G_tempfile(), G_free);
        file.path = path.get();
        file.stream = std::fopen(file.path.c_str(), "w+b");
        if (!file.stream)
            throw std::runtime_error("Unable to create spline scratch file for " +
                                     std::string(names[index]));
        for (int row = 0; row < rows; ++row)
            if (std::fwrite(zeroes.data(), sizeof(FCELL), zeroes.size(), file.stream) !=
                zeroes.size())
                throw std::runtime_error("Unable to initialize spline scratch rows");
        if (std::fflush(file.stream) != 0)
            throw std::runtime_error("Unable to flush spline scratch rows");
    }
}

FILE *RasterScratch::get(SplineRaster raster) const
{
    return files_[static_cast<std::size_t>(raster)].stream;
}
