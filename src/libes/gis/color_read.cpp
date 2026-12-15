/**********************************************************************
 *
 *  G_read_colors (name, mapset, colors)
 *      char *name                   name of map
 *      char *mapset                 mapset that map belongs to
 *      struct Colors *colors        structure to hold color info
 *
 *  Reads the color information associated with map layer "map"
 *  in mapset "mapset" into the structure "colors".
 *
 *  returns:    1  if successful
 *              0  if missing, but default colors generated
 *             -1  on fail
 *
 *  note:   If a secondary color file for map name "name" exists
 *          in the current project, that color file is read.  This
 *          allows the user to define their own color lookup tables
 *          for cell maps found in other mapsets.
 *
 *          Warning message is printed if the color file is
 *          missing or invalid.
 *********************************************************************/

#include <gis/implementation.h>
#include "gis.h"
#include "glocale.h"
#include <cmath>
#include <cstring>
#include <limits>
#include <gis/gis_paths.h>
#include <gis/raster_metadata.h>

static int read_colors(const char *element, const char *name, const char *mapset, struct Colors *colors);
static int read_new_colors(FILE *file, struct Colors *colors);
static int read_old_colors(FILE *file, struct Colors *colors);


/*!
 * \brief read map layer color table
 *
 * The color table for the raster file
 * <b>name</b> in the specified <b>mapset</b> is read into the
 * <b>colors</b> structure.
 * If the data layer has no color table, a default color table is generated and
 * 0 is returned. If there is an error reading the color table, a diagnostic
 * message is printed and -1 is returned. If the color table is read ok, 1 is
 * returned.
 *
 *  \param name
 *  \param mapset
 *  \param colors
 *  \return int
 */


/*!
 * \brief
 *
 * This routine reads the rules from the color
 * file. If the input raster map is is a floating-point map it calls <tt>G_mark_colors_as_fp()</tt>.
 *
 *  \return int
 */

int G_read_colors(char *name, char *mapset, struct Colors *colors)
{
    G_init_colors(colors);
    const char *qualifier = gis_mapset_separator(name);
    std::string owner = mapset && *mapset ? mapset : qualifier ? qualifier + 1 : "";
    std::string filename = gis_raster_name(name, owner.c_str());
    if (filename.empty())
        return -1;
    if (owner.empty())
    {
        owner = gis_find_raster_mapset(filename.data(), nullptr);
        if (owner.empty())
            owner = G_mapset();
    }
    if (G_legal_filename(owner.data()) == -1)
        return -1;

    const bool floating = gis_raster_map_type(filename.c_str(), owner.c_str()) != CELL_TYPE;

    /* First look for a secondary color table in the current mapset. */
    const std::string secondary = "colr2/" + owner;
    int status = read_colors(secondary.c_str(), filename.c_str(), G_mapset(), colors);
    if (status < 0)
    {
        /* Now look for the regular color table. */
        status = read_colors("colr", filename.c_str(), owner.c_str(), colors);
    }
    if (floating)
        G_mark_colors_as_fp(colors);
    if (status >= 0)
        return 1;

    if (status == -2)
    {
        if (floating)
        {
            struct FPRange range;
            if (G_read_fp_range(filename.data(), owner.data(), &range) >= 0)
            {
                DCELL min, max;
                G_get_fp_range_min_max(&range, &min, &max);
                if (!G_is_d_null_value(&min) && !G_is_d_null_value(&max))
                    G_make_rainbow_fp_colors(colors, min, max);
                return 0;
            }
        }
        else
        {
            struct Range range;
            if (G_read_range(filename.data(), owner.data(), &range) >= 0)
            {
                CELL min, max;
                G_get_range_min_max(&range, &min, &max);
                if (!G_is_c_null_value(&min) && !G_is_c_null_value(&max))
                    G_make_rainbow_colors(colors, min, max);
                return 0;
            }
        }
    }

    G_warning(_("color support for [%s] in mapset [%s] %s"),
              filename.c_str(), owner.c_str(), status == -2 ? "missing" : "invalid");
    return -1;
}

static int read_colors(const char *element, const char *name, const char *mapset, struct Colors *colors)
{
    FILE *fd ;
    int stat;
    char buf[1024] ;

    if (!(fd = gis_open_mapset_file(element, name, mapset)))
	return -2;

/*
 * first line in 4.0 color files is %
 * otherwise it is pre 4.0
 */
    if (fgets(buf,sizeof buf,fd) == NULL)
    {
	fclose (fd);
	return -1;
    }
    if (fseek(fd, 0L, SEEK_SET) != 0)
    {
        fclose(fd);
        return -1;
    }

    G_strip (buf);
    if (*buf == '%') /* 4.0 format */
    {
	stat = read_new_colors (fd, colors);
	colors->version = 0; /* 4.0 format */
    }
    else
    {
	stat = read_old_colors (fd, colors);
	colors->version = -1; /* pre 4.0 format */
    }
    const bool read_ok = !ferror(fd);
    const int closed = fclose(fd);
    if (stat < 0 || !read_ok || closed != 0)
    {
        G_free_colors(colors);
        return -1;
    }
    return stat;
}

/* parse input lines with the following formats
 *   val1:r:g:b val2:r:g:b
 *   val:r:g:b          (implies cat1==cat2)
 *
 * r:g:b can be just a single grey level
 *   cat1:x cat2:y
 *   cat:x
 *
 * optional lines are
 *    invert            invert color table
 *    shift:n           where n is the amount to shift the color table
 */
struct ColorEndpoint
{
    DCELL value;
    int red, green, blue;
};

static bool parse_channels(const char *text, ColorEndpoint &color)
{
    const int count = sscanf(text, "%d:%d:%d", &color.red, &color.green, &color.blue);
    if (count == 1)
        color.green = color.blue = color.red;
    return count == 1 || count == 3;
}

static bool parse_endpoint(const char *word, ColorEndpoint &color)
{
    int consumed = 0;
    return sscanf(word, "%lf:%n", &color.value, &consumed) == 1 &&
           consumed != 0 && std::isfinite(color.value) &&
           parse_channels(word + consumed, color);
}

static int read_new_colors(FILE *file, struct Colors *colors)
{
    char line[1024];
    if (!fgets(line, sizeof line, file))
        return -1;
    G_strip(line);

    DCELL min, max;
    if (sscanf(line + 1, "%lf %lf", &min, &max) == 2 &&
        std::isfinite(min) && std::isfinite(max))
        G_set_d_color_range(min, max, colors);

    bool modular = false;
    while (fgets(line, sizeof line, file))
    {
        char first[256] = {};
        char second[256] = {};
        const int count = sscanf(line, "%255s %255s", first, second);
        if (count < 1)
            continue;

        DCELL shift;
        if ((sscanf(first, "shift:%lf", &shift) == 1 ||
             (strcmp(first, "shift:") == 0 && sscanf(second, "%lf", &shift) == 1)) &&
            std::isfinite(shift))
            G_shift_d_colors(shift, colors);
        else if (strcmp(first, "invert") == 0)
            G_invert_colors(colors);
        else if (strcmp(first, "%%") == 0)
            modular = !modular;
        else
        {
            ColorEndpoint low, high;
            if (strncmp(first, "nv:", 3) == 0 && parse_channels(first + 3, low))
                G_set_null_value_color(low.red, low.green, low.blue, colors);
            else if (strncmp(first, "*:", 2) == 0 && parse_channels(first + 2, low))
                G_set_default_color(low.red, low.green, low.blue, colors);
            else if (parse_endpoint(first, low))
            {
                high = low;
                if (count == 2 && !parse_endpoint(second, high))
                    continue;
                if (modular)
                    G_add_modular_d_raster_color_rule(&low.value, low.red, low.green, low.blue,
                        &high.value, high.red, high.green, high.blue, colors);
                else
                    G_add_d_raster_color_rule(&low.value, low.red, low.green, low.blue,
                        &high.value, high.red, high.green, high.blue, colors);
                /* fprintf(stderr, "adding rule %.2lf %d %d %d  %.2lf %d %d %d\n",
                   low.value, low.red, low.green, low.blue,
                   high.value, high.red, high.green, high.blue); */
            }
            /* Other lines are ignored. */
        }
    }
    return 1;
}

static int read_old_colors ( FILE *fd, struct Colors *colors )
{
    char buf[256] ;
    DCELL n;
    long min;
    float red_f, grn_f, blu_f;
    int red, grn, blu;
    int old;
    int zero;

    G_init_colors (colors);
/*
 * first line in pre 3.0 color files is number of colors - ignore
 * otherwise it is #min first color, and the next line is for color 0
 */
    if (fgets(buf,sizeof buf,fd) == NULL)
	return -1;

    G_strip (buf);
    if (*buf == '#') /* 3.0 format */
    {
	old = 0;
	if (sscanf(buf+1, "%ld", &min) != 1 || min < std::numeric_limits<CELL>::min() || min > std::numeric_limits<CELL>::max())	/* first color */
	    return -1;
	zero = 1;
    }
    else
    {
	old = 1;
	min = 0;
	zero = 0;
    }

    colors->cmin = min;
    n = min;
    while (fgets (buf, sizeof buf, fd))
    {
	if (old)
	{
	    if (sscanf (buf, "%f %f %f", &red_f, &grn_f, &blu_f) != 3)
		return -1;

	    red = 256 * red_f;
	    grn = 256 * grn_f;
	    blu = 256 * blu_f;
	}
	else
	{
	    switch (sscanf (buf, "%d %d %d", &red, &grn, &blu))
	    {
	    case 1: blu = grn = red; break;
	    case 2: blu = grn; break;
	    case 3: break;
	    default: return -1;
	    }
	}
	if (zero)
	{
	    G_insert_color_into_lookup ((CELL)0, red, grn, blu, &colors->fixed);
	    zero = 0;
	}
	else
        {
            if (n > std::numeric_limits<CELL>::max() ||
                G_insert_color_into_lookup(static_cast<CELL>(n), red, grn, blu, &colors->fixed) < 0)
                return -1;
            ++n;
        }
    }
    colors->cmax = n-1;

    return 0 ;
}


/*!
 * \brief
 *
 * Sets a flag in
 * the <em>colors</em> structure that indicates that these colors should only be
 * looked up using floating-point raster data (not integer data).
 * In particular if this flag is set, the routine <tt>G_get_colors_min_max()</tt> should return min=-255$^3$ and max=255$^3$.
 *
 *  \param colors
 *  \return int
 */

int G_mark_colors_as_fp(struct Colors *colors)
{
    colors->is_float = 1;

    return 0;
}
