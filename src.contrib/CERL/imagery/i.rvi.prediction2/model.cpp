/******************************************************************************
NAME:                        model.c

PURPOSE    To calculate ground feature of each pixel by remote sensing data
	   using rvi regression model.
	After run r.rational.regression, a rvi model is coefficient vector
	amodel[7] and with the definition of:
			  a[0]x1 + a[1]x2 + a[2]x3 + a[6]
	ground feature = ---------------------------------
			  a[3]x1 + a[4]x2 + a[5]x3 + 1.0

******************************************************************************/
#include <cmath>
#include <cstdlib>
#include <limits>

#include "gis.h"
#include "rvi_model.h"

namespace
{
void predict(const double *model, CELL *const *band, int columns)
{
    for (int column = 0; column < columns; column++)
    {
        const CELL visible1 = band[0][column];
        const CELL visible2 = band[1][column];
        const CELL infrared = band[2][column];
        if (G_is_c_null_value(&visible1) || G_is_c_null_value(&visible2) ||
            G_is_c_null_value(&infrared))
        {
            G_set_c_null_value(&band[0][column], 1);
            continue;
        }
        const double denominator = model[3] * visible1 + model[4] * visible2 +
                                   model[5] * infrared + 1.0;
        const double numerator = model[0] * visible1 + model[1] * visible2 +
                                 model[2] * infrared + model[6];
        const double prediction = denominator ? numerator / denominator : std::numeric_limits<double>::quiet_NaN();
        if (!std::isfinite(prediction) || prediction < std::numeric_limits<CELL>::min() ||
            prediction > std::numeric_limits<CELL>::max())
            G_set_c_null_value(&band[0][column], 1);
        else
            band[0][column] = static_cast<CELL>(prediction);
    }
}
}

int run_rvi(const char *coefficients, char *const *bands, char *output)
{
    double model[7];
    FILE *input = fopen(coefficients, "r");
    if (!input)
        G_fatal_error("Cannot open regression model %s", coefficients);
    for (double &coefficient : model)
    {
        if (fscanf(input, "%lf", &coefficient) != 1 || !std::isfinite(coefficient))
        {
            fclose(input);
            G_fatal_error("The regression model must supply seven finite coefficients");
        }
    }
    fclose(input);

    constexpr int band_count = 3;
    int cells[band_count];
    CELL *row[band_count];
    for (int band = 0; band < band_count; band++)
    {
        char *mapset = G_find_cell2(bands[band], "");
        if (!mapset || (cells[band] = G_open_cell_old(bands[band], mapset)) < 0)
            G_fatal_error("Cannot open input raster %s", bands[band]);
        row[band] = G_allocate_c_raster_buf();
    }
    const int raster = G_open_cell_new(output);
    if (raster < 0)
        G_fatal_error("Cannot create raster %s", output);

    const int rows = G_window_rows();
    const int columns = G_window_cols();
    for (int index = 0; index < rows; index++)
    {
        for (int band = 0; band < band_count; band++)
            if (G_get_c_raster_row(cells[band], row[band], index) < 0)
                G_fatal_error("Cannot read input raster row %d", index + 1);
        predict(model, row, columns);
        if (G_put_c_raster_row(raster, row[0]) < 0)
            G_fatal_error("Cannot write regression raster row %d", index + 1);
        G_percent(index + 1, rows, 2);
    }
    G_close_cell(raster);
    /* Close the input maps, free row buffers and set a grayscale color table. */
    for (int band = 0; band < band_count; band++)
    {
        G_close_cell(cells[band]);
        G_free(row[band]);
    }
    struct Range range;
    if (G_read_range(output, G_mapset(), &range) > 0)
    {
        CELL minimum, maximum;
        G_get_range_min_max(&range, &minimum, &maximum);
        if (!G_is_c_null_value(&minimum) && !G_is_c_null_value(&maximum))
        {
            struct Colors colors;
            G_make_grey_scale_colors(&colors, minimum, maximum);
            G_write_colors(output, G_mapset(), &colors);
            G_free_colors(&colors);
        }
    }

    return EXIT_SUCCESS;
}
