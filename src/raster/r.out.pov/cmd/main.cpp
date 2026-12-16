/* r.out.pov v1.0 beta
   convert grass raster to tga height-field for POVray.

   Persistence of Vision (POV) raytracer can use a height-field
   defined in a Targa (.TGA) image file format where the RGB pixel
   values are 24 bits (3 bytes). A 16 bit unsigned integer height-field
   value is assigned as follows:
     RED    high byte
     GREEN  low byte
     BLUE   empty

   This code is based on code by W.D. Kirby who wrote DEM2XYZ in 1996.

   Author: Klaus Meyer, GEUM.tec GbR, eMail: GEUM.tec@geum.de
   Date: July 1998
*/

#include "gis.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

static void write_header(FILE *output, int width, int height);

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct
    {
	struct Option *map ;
        struct Option *tga ;
	struct Option *hftype ;
        struct Option *bias ;
        struct Option *scaleFactor ;
    } parm;

    G_gisinit (argv[0]);

	module = G_define_module();
    module->description =
		"Converts a raster map layer into a height-field file for POVRAY.";

/* Define the different options */

    parm.map = G_define_option() ;
    parm.map->key        = "map";
    parm.map->type       = TYPE_STRING;
    parm.map->required   = YES;
    parm.map->gisprompt  = "old,cell,raster" ;
    parm.map->description= "Name of an existing raster map" ;

    parm.tga = G_define_option() ;
    parm.tga->key        = "tga";
    parm.tga->type       = TYPE_STRING;
    parm.tga->required   = YES;
    parm.tga->description= "Name of output povray file (TGA height field file)" ;

    parm.hftype = G_define_option() ;
    parm.hftype->key        = "hftype";
    parm.hftype->type       = TYPE_INTEGER;
    parm.hftype->required   = NO;
    parm.hftype->options    = "0,1";
    parm.hftype->answer     = "0";
    parm.hftype->description= "Height-field type (0=actual heights 1=normalized)";

    parm.bias = G_define_option() ;
    parm.bias->key        = "bias";
    parm.bias->type       = TYPE_DOUBLE;
    parm.bias->required   = NO;
    parm.bias->description= "Elevation bias";

    parm.scaleFactor = G_define_option() ;
    parm.scaleFactor->key        = "scale";
    parm.scaleFactor->type       = TYPE_DOUBLE;
    parm.scaleFactor->required   = NO;
    parm.scaleFactor->description= "Vertical scaling factor";

    if (G_parser(argc, argv))
        exit (-1);


    const bool normalize = atoi(parm.hftype->answer) == 1;
    const double bias = parm.bias->answer ? atof(parm.bias->answer) : 0.0;
    const double vertical_scale = parm.scaleFactor->answer ?
        atof(parm.scaleFactor->answer) : 1.0;    /* stretch or shrink elevations */
    if (!std::isfinite(bias) || !std::isfinite(vertical_scale))
        G_fatal_error("Elevation bias and scale must be finite");

    char *name = parm.map->answer;
    char any_mapset[] = "";
    char *mapset = G_find_cell2(name, any_mapset);
    if (!mapset)
        G_fatal_error("Raster <%s> not found", name);
    const int fd = G_open_cell_old(name, mapset);
    if (fd < 0)
        G_fatal_error("Unable to open raster <%s>", name);

    const int height = G_window_rows();
    const int width = G_window_cols();
    /* A TGA header stores the number of columns and rows in 16 bits each. */
    if (width <= 0 || height <= 0 || width > 65535 || height > 65535)
        G_fatal_error("TGA dimensions must be between 1 and 65535 pixels");
    FILE *output = fopen(parm.tga->answer, "wb");
    if (!output)
        G_fatal_error("Unable to open height-field output <%s>", parm.tga->answer);

    struct FPRange range;
    DCELL minimum, maximum;
    if (G_read_fp_range(name, mapset, &range) < 0)
        G_fatal_error("Unable to read elevation range for <%s>", name);
    G_get_fp_range_min_max(&range, &minimum, &maximum);
    if (!G_is_d_null_value(&minimum) && minimum < 0)
        G_warning("Negative elevation values in input");

    /* Normalize using max value of unsigned short integer (16 bit). */
    const DCELL peak_sample = vertical_scale < 0 ? minimum : maximum;
    const double peak = G_is_d_null_value(&peak_sample) ? 0.0 :
        peak_sample * vertical_scale + bias;
    const double factor = normalize && peak > 0 ? 65535.0 / peak : 1.0;

    /* Write the TGA image file header. */
    write_header(output, width, height);

    /* Read profiles and encode the height of each cell. */
    std::vector<DCELL> raster(width);
    for (int row = 0; row < height; ++row) {
        G_percent(row, height, 2);
        if (G_get_d_raster_row(fd, raster.data(), row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);
        for (DCELL sample : raster) {
            const double elevation = G_is_d_null_value(&sample) ?
                0.0 : sample;  /* elevation for empty points */
            const int value = static_cast<int>(std::clamp(
                (elevation * vertical_scale + bias) * factor, 0.0, 65535.0));
            /* TGA stores blue first, then the low and high height bytes. */
            putc(0, output);          /* Blue empty */
            putc(value & 255, output); /* Green low byte */
            putc(value >> 8, output);  /* Red high byte */
        }
    }
    G_percent(height, height, 2);
    if (fclose(output) != 0)
        G_fatal_error("Unable to finish writing the height field");
    G_close_cell(fd);
    return 0;
}

static void write_header(FILE *output, int width, int height)
{
    /* Write TGA image header: 00, 00, 02, then 7 00's. */
    for (int i = 0; i < 10; ++i)
        putc(i == 2 ? i : 0, output);

    putc(0, output);  /* y origin set to "First_Line" */
    putc(0, output);

    putc(width & 255, output);  /* write width and height */
    putc(width >> 8, output);
    putc(height & 255, output);
    putc(height >> 8, output);
    putc(24, output);  /* 24 bits/pixel (16 million colors!) */
    putc(32, output);  /* Bitmask, pertinent bit: top-down raster */
}
