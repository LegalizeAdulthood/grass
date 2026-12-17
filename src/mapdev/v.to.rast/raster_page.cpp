#include "raster_page.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>

RasterPage *RasterPage::active_ = nullptr;

RasterPage::RasterPage(int maximum_rows, CELL minimum_category, CELL maximum_category)
{
    G_get_set_window(&region_);
    if (region_.rows <= 0 || region_.cols <= 0)
        throw std::runtime_error("Invalid raster region dimensions");

    capacity_ = std::min(region_.rows, maximum_rows > 0 ? maximum_rows : 512);
    const std::size_t rows = capacity_;
    const std::size_t cols = region_.cols;
    if (rows > std::numeric_limits<std::size_t>::max() / cols)
        throw std::length_error("Raster page is too large");
    const std::size_t size = rows * cols;

    // Store only as many bytes per pixel as the vector categories require.
    if (minimum_category >= std::numeric_limits<signed char>::min() &&
        maximum_category <= std::numeric_limits<signed char>::max())
        pixels_.emplace<std::vector<signed char>>(size);
    else if (minimum_category >= 0 &&
             maximum_category <= std::numeric_limits<unsigned char>::max())
        pixels_.emplace<std::vector<unsigned char>>(size);
    else if (minimum_category >= std::numeric_limits<short>::min() &&
             maximum_category <= std::numeric_limits<short>::max())
        pixels_.emplace<std::vector<short>>(size);
    else
        pixels_.emplace<std::vector<CELL>>(size);

    nulls_.resize(size);
    row_.resize(cols);
}

RasterPage::~RasterPage()
{
    if (active_ == this)
    {
        active_ = nullptr;
        if (plot_active_)
            G_set_window(&region_);
    }
}

int RasterPage::count() const
{
    return (region_.rows - 1) / capacity_ + 1;
}

bool RasterPage::begin()
{
    if (first_row_ >= region_.rows)
        return false;
    if (active_)
        throw std::logic_error("A vector raster page is already active");

    // Start each page with null cells. The category buffer needs only
    // initialized storage because it is ignored where the null flag is set.
    std::fill(nulls_.begin(), nulls_.end(), 1);

    plot_ = region_;
    plot_.rows = std::min(region_.rows - first_row_, capacity_);
    plot_.north = region_.north - first_row_ * region_.ns_res;
    plot_.south = plot_.north - plot_.rows * region_.ns_res;
    if (G_set_window(&plot_) < 0)
        throw std::runtime_error("Unable to set the plotting region for the raster page");
    active_ = this;
    plot_active_ = true;

    x_ = y_ = 0;
    G_setup_plot(-0.5, plot_.rows - 0.5, -0.5, plot_.cols - 0.5, move, segment);
    return true;
}

void RasterPage::set_category(CELL category)
{
    category_is_null_ = G_is_c_null_value(&category) != 0;
    category_ = category_is_null_ ? 0 : category;
}

void RasterPage::write(int raster)
{
    if (G_set_window(&region_) < 0)
        throw std::runtime_error("Unable to restore the output raster region");
    plot_active_ = false;
    active_ = nullptr;

    for (int row = 0; row < plot_.rows; ++row)
    {
        const std::size_t start = static_cast<std::size_t>(row) * region_.cols;
        std::visit([&](const auto &pixels) {
            std::copy_n(pixels.data() + start, region_.cols, row_.data());
        }, pixels_);
        G_insert_c_null_values(row_.data(), nulls_.data() + start, region_.cols);
        if (G_put_raster_row(raster, row_.data(), CELL_TYPE) < 0)
            throw std::runtime_error("Unable to write the vector raster row");
    }
    first_row_ += plot_.rows;
}

int RasterPage::move(int x, int y)
{
    active_->x_ = x;
    active_->y_ = y;
    return 0;
}

int RasterPage::segment(int x, int y)
{
    const RasterPage &page = *active_;
    if (!(page.x_ < 0 && x < 0) && !(page.y_ < 0 && y < 0) &&
        !(page.x_ >= page.plot_.cols && x >= page.plot_.cols) &&
        !(page.y_ >= page.plot_.rows && y >= page.plot_.rows))
        G_bresenham_line(page.x_, page.y_, x, y, plot_cell);

    return move(x, y);
}

int RasterPage::plot_cell(int x, int y)
{
    RasterPage &page = *active_;
    if (x < 0 || y < 0 || x >= page.plot_.cols || y >= page.plot_.rows)
        return 0;

    const std::size_t pixel = static_cast<std::size_t>(y) * page.plot_.cols + x;
    std::visit([&](auto &pixels) {
        using Buffer = std::decay_t<decltype(pixels)>;
        pixels[pixel] = static_cast<typename Buffer::value_type>(page.category_);
    }, page.pixels_);
    page.nulls_[pixel] = page.category_is_null_;
    return 0;
}
