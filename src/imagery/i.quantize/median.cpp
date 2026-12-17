/*
 * this program is a modified version of what was originally in the tiff
 * distribution
 */

/*
 * Apply median cut on an image.
 *
 * median [-c n] [-f] [-s] [-v] input output
 *	-c n	-	set colortable size.  Default is 256.
 *			Must be a power of 2.
 *	-f	- 	use Floyd-Steinberg dithering.
 *	-v	-	verbose
 *
 *
 * Notes:
 *
 * [1] Floyd-Steinberg dither:
 *  I should point out that the actual fractions we used were, assuming
 *  you are at X, moving left to right:
 *
 *		    X     7/16
 *	     3/16   5/16  1/16
 *
 *  Note that the error goes to four neighbors, not three.  I think this
 *  will probably do better (at least for black and white) than the
 *  3/8-3/8-1/4 distribution, at the cost of greater processing.  I have
 *  seen the 3/8-3/8-1/4 distribution described as "our" algorithm before,
 *  but I have no idea who the credit really belongs to.
 *
 *  Also, I should add that if you do zig-zag scanning (see my immediately
 *  previous message), it is sufficient (but not quite as good) to send
 *  half the error one pixel ahead (e.g. to the right on lines you scan
 *  left to right), and half one pixel straight down.  Again, this is for
 *  black and white;  I've not tried it with color.
 *  --
 *					    Lou Steinberg
 *
 * [2] Color Image Quantization for Frame Buffer Display, Paul Heckbert,
 *	Siggraph '82 proceedings, pp. 297-307
 */
#include "median.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace imagery
{
namespace
{
/* Retain the five most significant bits of each color channel. */
constexpr int bin_bits = 5;
constexpr int bin_width = 1 << bin_bits;
constexpr int color_shift = 8 - bin_bits;

Rgb bin_channels(int bin)
{
    return {{bin / (bin_width * bin_width), (bin / bin_width) % bin_width, bin % bin_width}};
}

struct ColorBox
{
    std::vector<int> bins;
    Rgb minimum{}, maximum{};
    std::uint64_t count = 0;

    int longest_axis() const
    {
        int axis = 0;
        for (int channel = 1; channel < 3; channel++)
            if (maximum[channel] - minimum[channel] > maximum[axis] - minimum[axis])
                axis = channel;
        return axis;
    }
};

ColorBox make_box(const std::vector<int> &bins, std::size_t first, std::size_t last,
                  const std::vector<std::uint64_t> &histogram)
{
    ColorBox box;
    box.bins.assign(bins.begin() + first, bins.begin() + last);
    box.minimum.fill(bin_width - 1);
    for (int bin : box.bins)
    {
        const Rgb color = bin_channels(bin);
        for (int channel = 0; channel < 3; channel++)
        {
            box.minimum[channel] = std::min(box.minimum[channel], color[channel]);
            box.maximum[channel] = std::max(box.maximum[channel], color[channel]);
        }
        box.count += histogram[bin];
    }
    return box;
}

ColorBox *largest_box(std::vector<ColorBox> &boxes)
{
    ColorBox *largest = nullptr;
    for (ColorBox &box : boxes)
        if (box.bins.size() > 1 && (!largest || box.count > largest->count))
            largest = &box;
    return largest;
}

void split_box(ColorBox &box, std::vector<ColorBox> &boxes,
               const std::vector<std::uint64_t> &histogram)
{
    const int axis = box.longest_axis();
    const auto channel_at = [axis](int bin) { return bin_channels(bin)[axis]; };
    auto &bins = box.bins;
    std::sort(bins.begin(), bins.end(), [channel_at](int left, int right) {
        return channel_at(left) < channel_at(right);
    });

    /* Split the longest color dimension at a populated median boundary. */
    std::size_t boundary = 0;
    std::uint64_t count = 0;
    for (std::size_t index = 1; index < bins.size(); index++)
    {
        count += histogram[bins[index - 1]];
        if (channel_at(bins[index - 1]) != channel_at(bins[index]))
        {
            boundary = index;
            if (count >= box.count / 2 + box.count % 2)
                break;
        }
    }

    ColorBox lower = make_box(bins, 0, boundary, histogram);
    ColorBox upper = make_box(bins, boundary, bins.size(), histogram);
    box = std::move(lower);
    boxes.push_back(std::move(upper));
}

unsigned char nearest_color(const Rgb &color, const std::vector<Rgb> &palette)
{
    int best_distance = std::numeric_limits<int>::max();
    std::size_t best = 0;
    for (std::size_t index = 0; index < palette.size(); index++)
    {
        int distance = 0;
        for (int channel = 0; channel < 3; channel++)
        {
            const int delta = (color[channel] << color_shift) - palette[index][channel];
            distance += delta * delta;
        }
        if (distance < best_distance)
        {
            best_distance = distance;
            best = index;
        }
    }
    return static_cast<unsigned char>(best);
}
}

int color_bin(const Rgb &color)
{
    return ((color[0] >> color_shift) * bin_width + (color[1] >> color_shift)) *
           bin_width + (color[2] >> color_shift);
}

QuantizedColors median_cut(const std::vector<std::uint64_t> &histogram,
                           std::size_t max_colors)
{
    if (histogram.size() != color_bin_count || max_colors == 0 ||
        max_colors > max_palette_colors)
        throw std::invalid_argument("Invalid median cut histogram or palette size");

    /* Initialize the first box with the occupied histogram bins. */
    std::vector<int> bins;
    for (std::size_t index = 0; index < histogram.size(); index++)
        if (histogram[index])
            bins.push_back(static_cast<int>(index));

    QuantizedColors result;
    if (bins.empty())
        return result;

    /* Subdivide the most populous box until all colors are assigned. */
    std::vector<ColorBox> boxes;
    boxes.reserve(max_colors);
    boxes.push_back(make_box(bins, 0, bins.size(), histogram));
    while (boxes.size() < max_colors)
    {
        ColorBox *box = largest_box(boxes);
        if (!box)
            break;
        split_box(*box, boxes, histogram);
    }

    /* Each box is represented by the midpoint of its occupied ranges. */
    for (const ColorBox &box : boxes)
    {
        Rgb color{};
        for (int channel = 0; channel < 3; channel++)
            color[channel] = ((box.minimum[channel] + box.maximum[channel]) << color_shift) / 2;
        result.palette.push_back(color);
    }

    /* Straight quantization maps each histogram bin to its closest color. */
    result.index.resize(color_bin_count);
    for (std::size_t bin = 0; bin < color_bin_count; bin++)
        result.index[bin] = nearest_color(bin_channels(static_cast<int>(bin)), result.palette);
    return result;
}
}
