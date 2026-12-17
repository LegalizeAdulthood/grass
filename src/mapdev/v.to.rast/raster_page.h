#ifndef GRASS_VECTOR_RASTER_PAGE_H
#define GRASS_VECTOR_RASTER_PAGE_H

#include "gis.h"

#include <variant>
#include <vector>

class RasterPage
{
public:
    RasterPage(int maximum_rows, CELL minimum_category, CELL maximum_category);
    ~RasterPage();

    RasterPage(const RasterPage &) = delete;
    RasterPage &operator=(const RasterPage &) = delete;

    int count() const;
    bool begin();
    void set_category(CELL category);
    void write(int raster);

private:
    static int move(int x, int y);
    static int segment(int x, int y);
    static int plot_cell(int x, int y);

    // The GIS plotting callbacks are shared by the currently active page.
    static RasterPage *active_;

    Cell_head region_{};
    Cell_head plot_{};
    int capacity_ = 0;
    int first_row_ = 0;
    int x_ = 0;
    int y_ = 0;
    CELL category_ = 0;
    char category_is_null_ = 0;
    bool plot_active_ = false;

    std::variant<std::vector<signed char>, std::vector<unsigned char>,
                 std::vector<short>, std::vector<CELL>> pixels_;
    std::vector<char> nulls_;
    std::vector<CELL> row_;
};

#endif
