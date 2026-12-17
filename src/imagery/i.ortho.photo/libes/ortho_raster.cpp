#include "ortho_raster.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

namespace
{
class ElevationRows
{
public:
    ElevationRows(TargetLocation &target, char *elevation, char *mapset)
        : rows(target.window.cols), path(temporary_path())
    {
        try
        {
            copy_rows(target, elevation, mapset);
            input.open(path, std::ios::binary);
            if (!input)
                throw std::runtime_error("Cannot open the orthophoto elevation scratch file");
        }
        catch (...)
        {
            remove_file();
            throw;
        }
    }

    ~ElevationRows() { remove_file(); }
    ElevationRows(const ElevationRows &) = delete;
    ElevationRows &operator=(const ElevationRows &) = delete;

    void rewind()
    {
        input.clear();
        input.seekg(0);
        if (!input)
            throw std::runtime_error("Cannot rewind orthophoto elevations");
        current_row = -1;
    }

    DCELL at(int row, int column)
    {
        if (row != current_row)
        {
            if (!input.read(reinterpret_cast<char *>(rows.data()), row_bytes()))
                throw std::runtime_error("Cannot read an orthophoto elevation row");
            current_row = row;
        }
        return rows[column];
    }

private:
    static std::filesystem::path temporary_path()
    {
        const std::unique_ptr<char, decltype(&G_free)> path(G_tempfile(), G_free);
        return path.get();
    }

    void copy_rows(TargetLocation &target, char *elevation, char *mapset)
    {
        std::ofstream output(path, std::ios::binary);
        if (!output)
            throw std::runtime_error("Cannot create orthophoto elevation scratch file");

        target.select(true);
        /* The target's elevation surface must cover the selected region. */
        G_suppress_masking();
        G_set_window(&target.window);
        const int descriptor = G_open_cell_old(elevation, mapset);
        if (descriptor < 0)
        {
            target.select(false);
            throw std::runtime_error("Cannot open the orthophoto elevation raster");
        }
        try
        {
            for (int row = 0; row < target.window.rows; row++)
            {
                if (G_get_d_raster_row(descriptor, rows.data(), row) < 0 ||
                    !output.write(reinterpret_cast<const char *>(rows.data()), row_bytes()))
                    throw std::runtime_error("Cannot copy the orthophoto elevation raster");
            }
            output.close();
            if (!output)
                throw std::runtime_error("Cannot finish orthophoto elevation scratch output");
        }
        catch (...)
        {
            G_close_cell(descriptor);
            target.select(false);
            throw;
        }
        G_close_cell(descriptor);
        target.select(false);
    }

    std::streamsize row_bytes() const
    {
        return static_cast<std::streamsize>(rows.size() * sizeof(DCELL));
    }

    void remove_file()
    {
        input.close();
        std::error_code ignored;
        std::filesystem::remove(path, ignored);
    }

    std::vector<DCELL> rows;
    std::filesystem::path path;
    std::ifstream input;
    int current_row = -1;
};
}

double active_mean_elevation(const Ortho_Control_Points &points)
{
    /* Use the terrain mean of active control points where the DEM has gaps. */
    int count = 0;
    double mean = 0.0;
    for (int point = 0; point < points.count; point++)
        if (points.status[point] > 0 && std::isfinite(points.z2[point]))
        {
            count++;
            mean += (points.z2[point] - mean) / count;
        }
    if (!count)
        throw std::runtime_error("No active elevations in the control point file");
    return mean;
}

void ortho_window(Cell_head &window, const Cell_head &reference,
                  Ortho_Image_Group &group, double mean_elevation)
{
    double west = std::numeric_limits<double>::infinity(), east = -west;
    double south = west, north = east;
    for (const double source_east : {reference.west, reference.east})
        for (const double source_north : {reference.south, reference.north})
        {
            double photo_x = 0, photo_y = 0;
            I_georef(source_east, source_north, &photo_x, &photo_y, group.E12, group.N12);
            double easting = 0, northing = 0;
            if (!I_inverse_ortho_ref(photo_x, photo_y, mean_elevation, &easting, &northing,
                                      nullptr, &group.camera_ref, group.XC, group.YC, group.ZC,
                                      group.omega, group.phi, group.kappa))
                throw std::runtime_error("Cannot project an orthophoto corner");
            west = std::min(west, easting);
            east = std::max(east, easting);
            south = std::min(south, northing);
            north = std::max(north, northing);
        }
    if (!(west < east && south < north))
        throw std::runtime_error("Orthophoto target region is empty");

    /* Luca Miori and Mauro Martinelli (2003): pad by 15% on each side
     * to avoid cutting off control-point estimates in mountainous terrain. */
    const double horizontal = east - west;
    const double vertical = north - south;
    window.west = west - 0.15 * horizontal;
    window.east = east + 0.15 * horizontal;
    window.south = south - 0.15 * vertical;
    window.north = north + 0.15 * vertical;
    window.ew_res = horizontal / reference.cols;
    window.ns_res = vertical / reference.rows;
    window.rows = reference.rows;
    window.cols = reference.cols;
}

void ortho_rasters(TargetLocation &target, Ortho_Image_Group &group,
                   const std::vector<RectificationOutput> &outputs,
                   char *elevation, char *elevation_mapset)
{
    if (target.window.rows < 1 || target.window.cols < 1)
        throw std::runtime_error("Invalid orthophoto target dimensions");
    const double mean_elevation = active_mean_elevation(group.control_points);
    ElevationRows terrain(target, elevation, elevation_mapset);
    const RasterTransform project = [&](int row, int column, double &east, double &north) {
        const DCELL sample = terrain.at(row, column);
        const double height = G_is_d_null_value(&sample) ? mean_elevation : sample;
        double photo_x = 0, photo_y = 0;
        if (!I_ortho_ref(east, north, height, &photo_x, &photo_y, nullptr,
                         &group.camera_ref, group.XC, group.YC, group.ZC,
                         group.omega, group.phi, group.kappa))
            return false;
        I_georef(photo_x, photo_y, &east, &north, group.E21, group.N21);
        return true;
    };
    for (const RectificationOutput &output : outputs)
    {
        terrain.rewind();
        rectify_raster(target, group.group_ref, output, project, "photo.rectify");
    }
}
