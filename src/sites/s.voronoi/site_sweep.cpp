#include "site_sweep.h"

#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>

#include "run_command.h"
#include "site.h"

namespace
{
std::filesystem::path temporary_path()
{
    const std::unique_ptr<char, decltype(&G_free)> name(G_tempfile(), G_free);
    return name.get();
}

void remove_temporary(const std::filesystem::path &path)
{
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
}

struct SweepInput
{
    std::filesystem::path path = temporary_path();

    ~SweepInput() { remove_temporary(path); }
};
}

std::vector<SweepPoint> sweep_points(FILE *input, Cell_head &region, bool all)
{
    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(input, &dimensions, &category, &strings, &numbers) != 0)
        throw std::runtime_error("Unable to determine the sites list format");
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Unable to allocate a sweep sites record");

    std::vector<SweepPoint> points;
    int status = 0;
    while ((status = G_site_get(input, site.get())) == 0)
    {
        if (!std::isfinite(site->east) || !std::isfinite(site->north))
            throw std::runtime_error("Nonfinite coordinates in sweep input");
        if (all || G_site_in_region(site.get(), &region))
            points.push_back({site->east, site->north});
    }
    if (status != EOF || ferror(input))
        throw std::runtime_error("Unable to read a sweep sites record");
    rewind(input);
    return points;
}

SweepResult::SweepResult(const std::vector<SweepPoint> &points, const char *option)
    : output(temporary_path())
{
    try
    {
        const SweepInput input;
        std::unique_ptr<FILE, decltype(&fclose)> source(fopen(input.path.string().c_str(), "w"), fclose);
        if (!source)
            throw std::runtime_error("Cannot open sweep input scratch file");

        for (const SweepPoint &point : points)
            if (fprintf(source.get(), "%.17g %.17g\n", point.east, point.north) < 0)
                throw std::runtime_error("Cannot write sweep coordinates");
        if (fclose(source.release()) == EOF)
            throw std::runtime_error("Cannot close sweep input scratch file");

        std::unique_ptr<FILE, decltype(&fclose)> result(fopen(output.string().c_str(), "w+b"), fclose);
        if (!result)
            throw std::runtime_error("Cannot open sweep output scratch file");
        const std::filesystem::path executable = std::filesystem::path(G_gisbase()) /
            "etc" / (std::string("s.sweep") + GRASS_EXECUTABLE_SUFFIX);
        const std::string program = executable.string();
        const int status = run_command(program, {program, option, "--input", input.path.string()},
                                       result.get());
        if (status != 0)
            throw std::runtime_error("The staged s.sweep command failed");
        if (fclose(result.release()) == EOF)
            throw std::runtime_error("Cannot close sweep output scratch file");
    }
    catch (...)
    {
        remove_temporary(output);
        throw;
    }
}

SweepResult::~SweepResult()
{
    remove_temporary(output);
}
