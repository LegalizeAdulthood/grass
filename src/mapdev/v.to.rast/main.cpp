/* $Id$ */
#include "raster_features.h"
#include "raster_page.h"

#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
class RasterOutput
{
public:
    explicit RasterOutput(char *name) : descriptor_(G_open_cell_new(name))
    {
        if (descriptor_ < 0)
            throw std::runtime_error("Unable to create the output raster");
    }

    ~RasterOutput()
    {
        if (descriptor_ >= 0)
            G_unopen_cell(descriptor_);
    }

    int descriptor() const { return descriptor_; }

    void finish()
    {
        const int open = descriptor_;
        descriptor_ = -1;
        if (G_close_cell(open) < 0)
            throw std::runtime_error("Unable to finish the output raster");
    }

private:
    RasterOutput(const RasterOutput &) = delete;
    RasterOutput &operator=(const RasterOutput &) = delete;

    int descriptor_;
};

int parse_rows(const char *value)
{
    char *end = nullptr;
    errno = 0;
    const long rows = std::strtol(value, &end, 10);
    if (value == end || *end || errno == ERANGE ||
        rows < std::numeric_limits<int>::min() || rows > std::numeric_limits<int>::max())
        throw std::invalid_argument("The raster page row count is out of range");
    return static_cast<int>(rows);
}

void write_support(char *raster, char *vector, char *vector_mapset, long scale)
{
    History history{};
    if (G_read_history(raster, G_mapset(), &history) < 0)
    {
        char type[] = "raster";
        G_short_history(raster, type, &history);
    }
    // Store the vector map and original digitizing scale in raster history.
    G_strncpy(history.title, raster, sizeof(history.title) - 1);
    std::snprintf(history.datsrc_1, sizeof(history.datsrc_1),
                  "Vector Map: %s in mapset %s", vector, vector_mapset);
    std::snprintf(history.datsrc_2, sizeof(history.datsrc_2),
                  "Original Scale from Vector Map: 1:%ld", scale);
    if (G_write_history(raster, &history) < 0)
        throw std::runtime_error("Unable to write vector raster history");

    Range range{};
    if (G_read_range(raster, G_mapset(), &range) >= 0)
    {
        CELL minimum = 0;
        CELL maximum = 0;
        G_get_range_min_max(&range, &minimum, &maximum);
        if (!G_is_c_null_value(&minimum) && !G_is_c_null_value(&maximum))
        {
            Colors colors{};
            G_make_random_colors(&colors, minimum, maximum);
            const int status = G_write_colors(raster, G_mapset(), &colors);
            G_free_colors(&colors);
            if (status < 0)
                throw std::runtime_error("Unable to write vector raster colors");
        }
    }

    // Copy vector category labels when the map has a category file.
    char element[] = "dig_cats";
    if (G_find_file2(element, vector, vector_mapset))
    {
        Categories categories{};
        if (G_read_vector_cats(vector, vector_mapset, &categories) < 0)
            throw std::runtime_error("Unable to read the vector categories");
        const int status = G_write_cats(raster, &categories);
        G_free_cats(&categories);
        if (status < 0)
            throw std::runtime_error("Unable to write vector raster categories");
    }
}

void convert_vector(char *input, std::string output_name, int rows)
{
    const std::string::size_type qualifier = output_name.find('@');
    if (qualifier != std::string::npos)
    {
        if (output_name.substr(qualifier + 1) != G_mapset())
            throw std::invalid_argument("The raster must be in the current mapset");
        output_name.resize(qualifier);
    }
    if (output_name.find_first_of("/\\:") != std::string::npos ||
        G_legal_filename(output_name.data()) != 1)
        throw std::invalid_argument("Illegal raster map name");

    char search_mapsets[] = "";
    char *mapset = G_find_vector(input, search_mapsets);
    if (!mapset)
        throw std::runtime_error("Unable to find the input vector map");

    Map_info vector{};
    const int level = Vect_open_old(&vector, input, mapset);
    if (level != 2)
    {
        if (level > 0)
            Vect_close(&vector);
        throw std::runtime_error("Build vector topology with v.support before rasterizing");
    }
    std::unique_ptr<Map_info, decltype(&Vect_close)> opened(&vector, Vect_close);

    const long scale = vector.head.orig_scale;
    const VectorRasterFeatures features(vector);
    RasterPage page(rows, features.minimum_category(), features.maximum_category());
    RasterOutput raster(output_name.data());

    int number = 0;
    while (page.begin())
    {
        ++number;
        if (page.count() > 1)
            std::printf("Pass #%d (of %d)\n", number, page.count());
        features.draw(page);
        page.write(raster.descriptor());
    }
    if (Vect_close(opened.release()) != 0)
        throw std::runtime_error("Unable to close the input vector");
    raster.finish();
    write_support(output_name.data(), input, mapset, scale);
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Convert a GRASS vector map to a raster map.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Input vector map";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,cell,raster";
    output->description = "Output raster map";

    Option *rows = G_define_option();
    rows->key = "rows";
    rows->type = TYPE_INTEGER;
    char default_rows[] = "4096";
    rows->answer = default_rows;
    rows->description = "Maximum raster rows held in memory";

    if (G_parser(argc, argv))
        return 1;
    try
    {
        const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        convert_vector(input->answer, output->answer, parse_rows(rows->answer));
        const std::chrono::seconds elapsed =
            std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start);
        std::printf("Raster map <%s> done in %lld seconds.\n", output->answer,
                    static_cast<long long>(elapsed.count()));
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
