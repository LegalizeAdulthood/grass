/**********************************************************************
 *
 *  G_read_range (name, mapset, range)
 *      char *name                   name of map
 *      char *mapset                 mapset that map belongs to
 *      struct Range *range          struct to hold range info
 *
 *  Reads the data range information associated with map layer "map"
 *  in mapset "mapset"
 *
 *   returns:    1  if successful
 *               2  range is empty
 *               3  map is fp: get range from quant rules
 *              -1  on fail
 *
 *  note:   a warning message is printed if the file is missing or incorrect
 *
 **********************************************************************
 *
 *  G_read_fp_range (name, mapset, range)
 *      char *name                   name of map
 *      char *mapset                 mapset that map belongs to
 *      struct FPRange *range          struct to hold range info
 *
 *  Reads the fp data range information associated with map layer "map"
 *  in mapset "mapset" . If map is integer, the integer range is read
 *  and the max and min values are casted to doubles and copied to FPRange
 *
 *   returns:    1  if successful
 *               2  range is empty
 *              -1  on fail
 *
 *  note:   a warning message is printed if the file is missing or incorrect
 *
 **********************************************************************
 *
 *  G_write_[fp_]range (name, range)
 *      char *name                  name of map
 *      struct [FP]Range *range         struct holding range info
 *
 *  Writes the range information associated with map layer "map"
 *
 *   returns:    0  if successful
 *              -1  on fail (or if the map is fp )
 *
 **********************************************************************
 *
 * G_init_[fp_]range (range)
 *      struct [FP]Range *range         struct for range info
 *
 * initializes range structure for call to G_update_[fp_]range()
 *
 **********************************************************************
 *
 * G_construct_default_range (range)
 *      struct Range *range         struct for range info
 *
 *  returns 1 and range is set to DEFAULT_CELL_MIN
 *  and DEFAULT_SET_MAX, otherwise returns -1
 *
 **********************************************************************
 *
 * G_update_[fp_]range (cat, range)
 *    DCELL cat                    cat to be factored into range
 *    struct [FP]Range *range      struct for range info
 **********************************************************************
 *
 * G_row_update_[fp_]range (rast, range, data_type)
 *    void *rast                   raster row to be factored into range
 *    struct [FP]Range *range      struct for range info
 *    RASTER_MAP_TYPE data_type;
 **********************************************************************
 *
 * G_get_[fp_]range_min_max (range, min, max)
 *    struct [FP]Range *range;
 *    [D]CELL *min, *max;
 **********************************************************************/

#include <gis/implementation.h>
#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"
#include "grass_xdr.h"
#include <gis/raster_metadata.h>

#define DEFAULT_CELL_MIN 1
#define DEFAULT_CELL_MAX 255

/*-------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------*/

/* range functions for type "Range" */

/*-------------------------------------------------------------------------*/
int G_remove_fp_range(char *name)
{
    const char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (!filename.empty())
    {
        const std::string element = gis_raster_misc(filename.c_str());
        std::remove(gis_file_path(element.c_str(), "f_range", mapset).c_str());
    }
    return 0;
}

/*!
 * \brief
 *
 * Sets the integer range <em>r</em> to [1,255]
 *
 *  \param r
 *  \return int
 */

int G_construct_default_range ( struct Range *range)
{
    G_update_range (DEFAULT_CELL_MIN, range);
    G_update_range (DEFAULT_CELL_MAX, range);

    return 0;
}


static int read_integer_range(const char *name, const char *mapset,
                              struct Range *range)
{
    const std::string element = gis_raster_misc(name);
    if (FILE *file = gis_open_mapset_file(element.c_str(), "range", mapset))
    {
        char line[200];
        // A range file can exist without any bounds.
        const bool have_line = fgets(line, sizeof line, file) != nullptr;
        const bool read_ok = !ferror(file);
        const int close_status = fclose(file);
        if (read_ok && close_status == 0)
        {
            if (!have_line)
                return 2;

            CELL bounds[4];
            const int count = sscanf(line, "%d%d%d%d", &bounds[0], &bounds[1],
                                     &bounds[2], &bounds[3]);
            // A range line with no numbers has the wrong format.
            if (count > 0)
            {
                for (int i = 0; i < count; ++i)
                    // Four bounds mark the GRASS 4.1 format, where zero is NULL.
                    if (count < 4 || bounds[i] != 0)
                        G_update_range(bounds[i], range);
                return 1;
            }
        }
    }

    G_warning(_("can't read range file for [%s in %s]"), name, mapset);
    return -1;
}

static int read_floating_range(const char *name, const char *mapset,
                               struct FPRange *range)
{
    const std::string element = gis_raster_misc(name);
    if (FILE *file = gis_open_mapset_file(element.c_str(), "f_range", mapset, "rb"))
    {
        unsigned char bytes[2 * grass_xdr::double_size];
        const std::size_t count = fread(bytes, 1, sizeof bytes, file);
        const bool read_ok = !ferror(file);
        const int close_status = fclose(file);
        if (read_ok && close_status == 0)
        {
            // The legacy reader treats an empty or short file as an empty range.
            if (count != sizeof bytes)
                return 2;

            G_update_fp_range(grass_xdr::decode_double(bytes), range);
            G_update_fp_range(grass_xdr::decode_double(bytes + grass_xdr::double_size), range);
            return 1;
        }
    }

    G_warning(_("can't read f_range file for [%s in %s]"), name, mapset);
    return -1;
}

/*!
 * \brief
 *
 * Read the floating point range file <tt>f_range</tt>. This file is
 * written in binary using XDR format. If there is no defined min/max in <em>r</em>,
 * an empty <tt>f_range</tt>file is created.
 * An empty range file indicates that the min, max are undefined. This is a
 * valid case, and the result should be an initialized range struct with no
 * defined min/max.
 * A missing range file is reported as an error.
 *
 *  \param r
 *  \param name
 *  \param mapset
 *  \return int
 */

int G_read_fp_range(char *name, char *mapset, struct FPRange *range)
{
    G_init_fp_range(range);
    const std::string owner = gis_find_raster_mapset(name, mapset);
    if (owner.empty())
        return -1;

    if (gis_raster_map_type(name, owner.c_str()) == CELL_TYPE)
    {
        // For integer maps, read the integer range and convert it to double.
        struct Range integer_range;
        G_init_range(&integer_range);
        if (read_integer_range(name, owner.c_str(), &integer_range) < 0)
            return -1;
        // No integer bounds means the floating-point range is empty too.
        if (integer_range.first_time)
            return 2;

        G_update_fp_range(static_cast<DCELL>(integer_range.min), range);
        G_update_fp_range(static_cast<DCELL>(integer_range.max), range);
        return 1;
    }
    return read_floating_range(name, owner.c_str(), range);
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief read raster range
 *
 * This routine reads the range information for the
 * raster file <b>name</b> in <b>mapset</b> into the <b>range</b>
 * structure.
 * A diagnostic message is printed and -1 is returned if there is an error
 * reading the range file. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param mapset
 *  \param range
 *  \return int
 */


/*!
 * \brief
 *
 * Old range file (those with 4 numbers) should
 * treat zeros in this file as NULL-values. New range files (those with just 2
 * numbers) should treat these numbers as real data (zeros are real data in this
 * case).
 * An empty range file indicates that the min, max are undefined. This is a
 * valid case, and the result should be an initialized range struct with no
 * defined min/max.
 * A missing range file is reported as an error.
 *
 *  \return int
 */

int G_read_range(char *name, char *mapset, struct Range *range)
{
    G_init_range(range);
    std::string owner = gis_find_raster_mapset(name, mapset);
    if (owner.empty())
        return -1;

    // For floating-point maps, derive the integer range from the quant rules.
    if (gis_raster_map_type(name, owner.c_str()) == CELL_TYPE)
        return read_integer_range(name, owner.c_str(), range);

    struct Quant quant;
    if (G_read_quant(name, owner.data(), &quant) < 0)
    {
        G_quant_free(&quant);
        G_warning("G_read_range(): can't read quant rules for fp map %s@%s",
                  name, owner.c_str());
        return -1;
    }

    if (G_quant_is_truncate(&quant) || G_quant_is_round(&quant))
    {
        struct FPRange fp_range;
        G_init_fp_range(&fp_range);
        if (read_floating_range(name, owner.c_str(), &fp_range) < 0)
        {
            G_quant_free(&quant);
            return -1;
        }

        if (!fp_range.first_time)
        {
            G_update_range(G_quant_get_cell_value(&quant, fp_range.min), range);
            G_update_range(G_quant_get_cell_value(&quant, fp_range.max), range);
        }
    }
    else
    {
        DCELL fp_min, fp_max;
        CELL min, max;
        G_quant_get_limits(&quant, &fp_min, &fp_max, &min, &max);
        G_update_range(min, range);
        G_update_range(max, range);
    }

    G_quant_free(&quant);
    return 3;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief write raster range file
 *
 * This routine writes the range information for the raster file
 * <b>name</b> in the current mapset from the <b>range</b> structure.
 * A diagnostic message is printed and -1 is returned if there is an error
 * writing the range file. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param range
 *  \return int
 */


/*!
 * \brief
 *
 * This routine only writes 2 numbers (min,max) to the range
 * file, instead of the 4 (pmin,pmax,nmin,nmax) previously written. If there is no defined
 * min,max, an empty file is written.
 *
 *  \return int
 */

int G_write_range(char *name, struct Range *range)
{
    char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (!filename.empty() && G_raster_map_type(name, mapset) == CELL_TYPE)
    {
        const std::string element = gis_raster_misc(filename.c_str());
        if (FILE *file = gis_create_mapset_file(element.c_str(), "range"))
        {
            // A range that has never been updated is stored as an empty file.
            const bool written = range->first_time ||
                fprintf(file, "%ld %ld\n", static_cast<long>(range->min),
                        static_cast<long>(range->max)) >= 0;
            const int close_status = fclose(file);
            if (written && close_status == 0)
                return 0;

            // Remove the incomplete range file.
            std::remove(gis_file_path(element.c_str(), "range", mapset).c_str());
        }
    }

    G_warning(_("can't write range file for [%s in %s]"), name ? name : "", mapset);
    return -1;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief
 *
 * Write the floating point range
 * file <tt>f_range</tt>. This file is written in binary using XDR format. If
 * there is no defined min/max in <em>r</em>, an empty <tt>f_range</tt>file is
 * created.
 *
 *  \param r
 *  \return int
 */

int G_write_fp_range(char *name, struct FPRange *range)
{
    const char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (!filename.empty())
    {
        const std::string element = gis_raster_misc(filename.c_str());
        if (FILE *file = gis_create_mapset_file(element.c_str(), "f_range", "wb"))
        {
            bool written = true;
            // A range that has never been updated is stored as an empty file.
            if (!range->first_time)
            {
                unsigned char bytes[2 * grass_xdr::double_size];
                grass_xdr::encode_double(bytes, range->min);
                grass_xdr::encode_double(bytes + grass_xdr::double_size, range->max);
                written = fwrite(bytes, 1, sizeof bytes, file) == sizeof bytes;
            }

            const int close_status = fclose(file);
            if (written && close_status == 0)
                return 0;

            // Remove the incomplete range file.
            std::remove(gis_file_path(element.c_str(), "f_range", mapset).c_str());
        }
    }

    G_warning(_("can't write range file for [%s in %s]"), name ? name : "", mapset);
    return -1;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief update range structure
 *
 * Compares the <b>cat</b> value with the minimum and maximum
 * values in the <b>range</b> structure, modifying the range if <b>cat</b>
 * extends the range.
 *
 *  \param cat
 *  \param range
 *  \return int
 */


/*!
 * \brief
 *
 * NULL-values must be detected and ignored.
 *
 *  \return int
 */

int G_update_range ( CELL cat, struct Range *range)
{
    if (!G_is_c_null_value(&cat))
    {
        if (range->first_time)
        {
           range->first_time = 0;
           range->min = cat;
           range->max = cat;
           return 0;
        }
	if (cat < range->min)
	    range->min = cat;
	if (cat > range->max)
	    range->max = cat;
    }

    return 0;
}

/*-------------------------------------------------------------------------*/

int G_update_fp_range ( DCELL val, struct FPRange *range)
{
    if (!G_is_d_null_value(&val))
    {
        if (range->first_time)
        {
           range->first_time = 0;
           range->min = val;
           range->max = val;
           return 0;
        }
	if (val < range->min)
	    range->min = val;
	if (val > range->max)
	    range->max = val;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief update range structure
 *
 * This routine updates the <b>range</b> data
 * just like <i>G_update_range</i>, but for <b>n</b> values from the
 * <b>cell</b> array.
 *
 *  \param cell
 *  \param n
 *  \param range
 *  \return int
 */

int G_row_update_range ( CELL *cell,int n, struct Range *range)
{
    G_internal_row_update_range (cell, n, range, 0);

    return 0;
}

/*-------------------------------------------------------------------------*/

int G_internal_row_update_range (
    CELL *cell,int n,
    struct Range *range,
    int ignore_zeros)
{
    CELL cat;

    while (n-- > 0)
    {
	cat = *cell++;
        if (G_is_c_null_value(&cat) || (ignore_zeros && !cat))
           continue;
        if (range->first_time)
        {
           range->first_time = 0;
           range->min = cat;
           range->max = cat;
           continue;
        }
	if (cat < range->min)
	    range->min = cat;
	if (cat > range->max)
	    range->max = cat;
    }

    return 0;
}

/*-------------------------------------------------------------------------*/

int G_row_update_fp_range(void *row, int count, struct FPRange *range,
                          RASTER_MAP_TYPE data_type)
{
    const int cell_size = G_raster_size(data_type);
    for (; count > 0; --count, row = G_incr_void_ptr(row, cell_size))
        G_update_fp_range(G_get_raster_value_d(row, data_type), range);
    return 0;
}

/*-------------------------------------------------------------------------*/

/*!
 * \brief initialize range structure
 *
 * Initializes the <b>range</b> structure for updates by
 * <i>G_update_range</i> and <i>G_row_update_range.</i>
 *
 *  \param range
 *  \return int
 */


/*!
 * \brief
 *
 * Must set a flag in the range structure that indicates that
 * no min/max have been defined - probably a <tt>"first"</tt> boolean flag.
 *
 *  \return int
 */

int G_init_range (struct Range *range)
{
    G_set_c_null_value(&(range->min),1);
    G_set_c_null_value(&(range->max),1);
    range->first_time = 1;

    return 0;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief get range min and max
 *
 * The <b>min</b>inum and <b>max</b>imum CELL
 * values are extracted from the <b>range</b> structure.
 *
 *  \param range
 *  \param min
 *  \param max
 *  \return int
 */


/*!
 * \brief
 *
 * If the range structure has no defined min/max
 * (first!=0) there will not be a valid range. In this case the min and max returned must
 * be the NULL-value.
 *
 *  \return int
 */

int G_get_range_min_max(
    struct Range *range,
    CELL *min,CELL *max)
{
    if(range->first_time)
    {
       G_set_c_null_value(min,1);
       G_set_c_null_value(max,1);
    }
    else
    {
       if(G_is_c_null_value(&(range->min)))
           G_set_c_null_value(min,1);
       else
           *min = range->min;

       if(G_is_c_null_value(&(range->max)))
	   G_set_c_null_value(max,1);
       else
           *max = range->max;
    }

    return 0;
}

/*-------------------------------------------------------------------------*/

/*!
 * \brief
 *
 * Must set a flag in the range
 * structure that indicates that no min/max have been defined - probably a
 * <tt>"first"</tt> boolean flag.
 *
 *  \param r
 *  \return int
 */

int G_init_fp_range ( struct FPRange *range)
{
   G_set_d_null_value(&(range->min),1);
   G_set_d_null_value(&(range->max),1);
   range->first_time = 1;

    return 0;
}

/*-------------------------------------------------------------------------*/


/*!
 * \brief
 *
 * Extract the min/max from the range structure <em>r</em>.
 * If the range structure has no defined min/max (first!=0) there will not be a
 * valid range. In this case the min and max returned must be the NULL-value.
 *
 *  \param r
 *  \param min
 *  \param max
 *  \return int
 */

int G_get_fp_range_min_max(
    struct FPRange *range,
    DCELL *min,DCELL *max)
{
    if(range->first_time)
    {
       G_set_d_null_value(min,1);
       G_set_d_null_value(max,1);
    }
    else
    {
       if(G_is_d_null_value(&(range->min)))
           G_set_d_null_value(min,1);
       else
           *min = range->min;

       if(G_is_d_null_value(&(range->max)))
	   G_set_d_null_value(max,1);
       else
           *max = range->max;
    }

    return 0;
}

/*-------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------*/
