/* Batch rectification from Bob Covill's 2001 command, with fixes by
 * Markus Neteler. Floating raster support follows Pierre de Mouveaux
 * (April 2000), and scratch row writes retain Luca Palmeri's 1999 fixes. */

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "rectification.h"
#include "crs.h"

TargetLocation::TargetLocation(char *group)
{
    char location[1024], mapset[1024];
    if (!I_get_target(group, location, mapset))
        throw std::runtime_error("Set the imagery target with i.target");

    G_create_alt_env();
    select(true);
    try
    {
        G_setenv_in_memory("LOCATION_NAME", location);
        if (G_mapset_permissions(mapset) <= 0)
            throw std::runtime_error("Cannot write to the target mapset");
        G_setenv_in_memory("MAPSET", mapset);
        char wind[] = "WIND";
        const std::unique_ptr<char, decltype(&G_free)> error(
            G_internal_get_window(&window, nullptr, wind, mapset), G_free);
        if (error)
            throw std::runtime_error(std::string("Cannot read the target region: ") + error.get());
    }
    catch (...)
    {
        select(false);
        throw;
    }
    select(false);
}

TargetLocation::~TargetLocation() { select(false); }

void TargetLocation::select(bool target)
{
    if (target_active != target)
    {
        G_switch_env();
        target_active = target;
    }
}


namespace
{
using File = std::unique_ptr<FILE, decltype(&fclose)>;
using Buffer = std::unique_ptr<void, decltype(&G_free)>;

struct Transformation
{
    explicit Transformation(int order) : order(order) {}
    int order;
    double forward_east[10]{};
    double forward_north[10]{};
    double inverse_east[10]{};
    double inverse_north[10]{};
};

struct ControlPoints
{
    Control_Points points{};

    ~ControlPoints()
    {
        G_free(points.e1);
        G_free(points.n1);
        G_free(points.e2);
        G_free(points.n2);
        G_free(points.status);
    }
};

Transformation fit_transform(char *group, int order)
{
    ControlPoints control;
    if (I_get_control_points(group, &control.points) <= 0)
        throw std::runtime_error("Cannot read imagery control points");
    Transformation transform(order);
    const int status = CRS_compute_georef_equations(&control.points, transform.forward_east,
        transform.forward_north, transform.inverse_east, transform.inverse_north, order);
    if (status == 0)
        throw std::runtime_error("Insufficient active control points for this polynomial order");
    if (status != 1)
        throw std::runtime_error("The imagery control points cannot determine a transformation");
    return transform;
}

struct ScratchRaster
{
    const std::filesystem::path path;
    File file;

    ScratchRaster() : path(scratch_name()), file(fopen(path.string().c_str(), "w+b"), fclose)
    {
        if (!file)
            throw std::runtime_error("Cannot create rectification scratch file");
    }

    ~ScratchRaster()
    {
        file.reset();
        std::error_code ignored;
        std::filesystem::remove(path, ignored);
    }

private:
    static std::filesystem::path scratch_name()
    {
        const std::unique_ptr<char, decltype(&G_free)> name(G_tempfile(), G_free);
        return name.get();
    }
};

struct SourceRaster
{
    explicit SourceRaster(int descriptor) : descriptor(descriptor) {}
    ~SourceRaster() { G_close_cell(descriptor); }
    const int descriptor;
};

struct CachedRow
{
    Buffer cells{nullptr, G_free};
    int row = -1;
};

void resample(char *name, char *mapset, Cell_head source, const Cell_head &target,
              RASTER_MAP_TYPE type, const RasterTransform &transform, FILE *scratch)
{
    G_set_window(&source);
    const int descriptor = G_open_cell_old(name, mapset);
    if (descriptor < 0)
        throw std::runtime_error("Cannot open an input raster");
    const SourceRaster input(descriptor);
    const std::size_t size = G_raster_size(type);
    const Buffer row_buffer(G_malloc(static_cast<std::size_t>(target.cols) * size), G_free);

    /* Keep recently used rows so rotated cells can reuse source reads. */
    std::array<CachedRow, 16> rows;
    for (CachedRow &row : rows)
        row.cells.reset(G_allocate_raster_buf(type));

    for (int row = 0; row < target.rows; row++)
    {
        const double north = target.north - (row + 0.5) * target.ns_res;
        G_set_null_value(row_buffer.get(), target.cols, type);
        for (int column = 0; column < target.cols; column++)
        {
            double source_east = target.west + (column + 0.5) * target.ew_res;
            double source_north = north;
            if (!transform(row, column, source_east, source_north))
                continue;
            const double source_row = G_northing_to_row(source_north, &source);
            const double source_col = G_easting_to_col(source_east, &source);
            if (!(source_row >= 0 && source_row < source.rows &&
                  source_col >= 0 && source_col < source.cols))
                continue;

            const int index = static_cast<int>(source_row);
            CachedRow &read = rows[static_cast<std::size_t>(index) % rows.size()];
            if (read.row != index)
            {
                if (G_get_raster_row(descriptor, read.cells.get(), index, type) < 0)
                    throw std::runtime_error("Cannot read an input raster row");
                read.row = index;
            }
            char *destination = static_cast<char *>(row_buffer.get()) + size * column;
            const char *sample = static_cast<const char *>(read.cells.get()) +
                                 size * static_cast<int>(source_col);
            std::memcpy(destination, sample, size);
        }
        if (fwrite(row_buffer.get(), size, target.cols, scratch) != static_cast<std::size_t>(target.cols))
            throw std::runtime_error("Cannot finish a rectified scratch row");
    }
    if (fflush(scratch) != 0 || fseek(scratch, 0, SEEK_SET) != 0)
        throw std::runtime_error("Cannot rewind rectified rows");
}

void write_raster(std::string name, Cell_head &window, RASTER_MAP_TYPE type,
                  int format, FILE *scratch)
{
    G_set_window(&window);
    if (type == CELL_TYPE)
        G_set_cell_format(format);
    const Buffer row_buffer(G_allocate_raster_buf(type), G_free);
    const std::size_t size = G_raster_size(type);
    const int descriptor = G_open_raster_new(name.data(), type);
    if (descriptor < 0)
        throw std::runtime_error("Cannot write the rectified raster");
    for (int row = 0; row < window.rows; row++)
    {
        if (fread(row_buffer.get(), size, window.cols, scratch) != static_cast<std::size_t>(window.cols) ||
            G_put_raster_row(descriptor, row_buffer.get(), type) < 0)
        {
            G_unopen_cell(descriptor);
            throw std::runtime_error("Cannot write a rectified raster row");
        }
    }
    if (G_close_cell(descriptor) < 0)
        throw std::runtime_error("Cannot finish the rectified raster");
}

Cell_head get_source(const Ref &group, int index)
{
    Cell_head window{};
    if (G_get_cellhd(group.file[index].name, group.file[index].mapset, &window) < 0)
        throw std::runtime_error("Cannot read the input raster dimensions");
    return window;
}

void fit_window(const Cell_head &source, Cell_head &target, Transformation &transform)
{
    double west = std::numeric_limits<double>::infinity(), east = -west;
    double south = west, north = east;
    /* Use the four transformed corners of the reference raster. */
    for (const double source_east : {source.west, source.east})
        for (const double source_north : {source.south, source.north})
        {
            double x = 0.0, y = 0.0;
            if (CRS_georef(source_east, source_north, &x, &y, transform.forward_east,
                           transform.forward_north, transform.order) != 1 ||
                !std::isfinite(x) || !std::isfinite(y))
                throw std::runtime_error("Cannot calculate the target raster extent");
            west = std::min(west, x);
            east = std::max(east, x);
            south = std::min(south, y);
            north = std::max(north, y);
        }
    if (!(west < east && south < north))
        throw std::runtime_error("Imagery transform has a degenerate output extent");
    target.west = west;
    target.east = east;
    target.south = south;
    target.north = north;
    target.rows = source.rows;
    target.cols = source.cols;
    target.ns_res = (north - south) / target.rows;
    target.ew_res = (east - west) / target.cols;
}

}

void rectify_raster(TargetLocation &target, const Ref &group, const RectificationOutput &request,
                    const RasterTransform &transform, const char *program, int order)
{
    const int index = request.raster;
    std::string output = request.name;
    char *name = group.file[index].name, *mapset = group.file[index].mapset;
    if (G_legal_filename(output.data()) != 1)
        throw std::runtime_error("Output raster name is illegal: " + output);
    Cell_head source = get_source(group, index);
    const RASTER_MAP_TYPE type = G_raster_map_type(name, mapset);
    if (type < 0)
        throw std::runtime_error("Cannot read the source raster type");

    Categories categories{};
    Colors colors{};
    History history{};
    G_suppress_warnings(1);
    const bool has_categories = G_read_cats(name, mapset, &categories) >= 0;
    const bool has_colors = G_read_colors(name, mapset, &colors) > 0;
    G_suppress_warnings(0);
    std::unique_ptr<Categories, decltype(&G_free_cats)> labels(
        has_categories ? &categories : nullptr, G_free_cats);
    std::unique_ptr<Colors, decltype(&G_free_colors)> palette(
        has_colors ? &colors : nullptr, G_free_colors);
    char raster[] = "raster";
    G_short_history(name, raster, &history);

    ScratchRaster result;
    resample(name, mapset, source, target.window, type, transform, result.file.get());
    target.select(true);
    write_raster(output, target.window, type, source.format, result.file.get());
    if (has_categories && G_write_cats(output.data(), &categories) < 0)
        throw std::runtime_error("Cannot write rectified categories");
    if (has_colors)
        G_write_colors(output.data(), G_mapset(), &colors);

    snprintf(history.title, sizeof(history.title), "%s", output.c_str());
    snprintf(history.datsrc_1, sizeof(history.datsrc_1), "%s", name);
    snprintf(history.edhist[0], sizeof(history.edhist[0]), "Created from: %s", program);
    history.edlinecnt = 1;
    if (order > 0)
    {
        snprintf(history.edhist[1], sizeof(history.edhist[1]), "Transformation order = %d", order);
        history.edlinecnt = 2;
    }
    G_write_history(output.data(), &history);
    target.select(false);
    fprintf(stderr, "Rectified %s@%s as %s\n", name, mapset, output.c_str());
}

void rectify_group(TargetLocation &target, char *group_name, int order, const Ref &group,
                   const std::vector<RectificationOutput> &outputs, bool current,
                   int reference, RectificationWindowEditor edit)
{
    Transformation transform = fit_transform(group_name, order);
    if (outputs.empty())
        return;
    if (!current)
    {
        if (reference < 0)
            reference = outputs.front().raster;
        fit_window(get_source(group, reference), target.window, transform);
        if (edit && edit(target.window))
        {
            target.select(true);
            if (G_put_window(&target.window) < 0)
                throw std::runtime_error("Cannot save the target region");
            target.select(false);
            fprintf(stderr, "Saved the target region\n");
        }
    }

    const RasterTransform project = [&](int row, int column, double &east, double &north) {
        return CRS_georef(east, north, &east, &north, transform.inverse_east,
                          transform.inverse_north, transform.order) == 1;
    };
    /* Resample in the source location, then publish in the target location. */
    for (const RectificationOutput &output : outputs)
        rectify_raster(target, group, output, project, "i.rectify", order);
}
