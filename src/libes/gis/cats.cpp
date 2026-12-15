/**********************************************************************
 *
 * Code in this file works with category files.  There are two formats:
 * Pre 3.0 direct category encoding form:
 *
 *    2 categories
 *    Map Title
 *    Elevation: 1000.00 to 1005.00 feet
 *    Elevation: 1005.00 to 1010.00 feet
 *    Elevation: 1010.00 to 1015.00 feet
 *
 * 3.0 format
 *
 *    # 2 categories
 *    Map Title
 *    Elevation: $1.2 to $2.2 feet       ## Format Statement
 *    5.0 1000 5.0 1005                  ## Coefficients
 *
 * The coefficient line can be followed by explicit category labels
 * which override the format label generation.
 *    0:no data
 *    2:   .
 *    5:   .                             ## explicit category labels
 *    7:   .
 * explicit labels can be also of the form:
 *    5.5:5:9 label description
 *    or
 *    15:30  label description
 *
 * In the format line
 *   $1 refers to the value num*5.0+1000 (ie, using the first 2 coefficients)
 *   $2 refers to the value num*5.0+1005 (ie, using the last 2 coefficients)
 *
 *   $1.2 will print $1 with 2 decimal places.
 *
 * Also, the form $?xxx$yyy$ translates into yyy if the category is 1, xxx
 * otherwise. The $yyy$ is optional. Thus
 *
 *   $1 meter$?s
 *
 * will become: 1 meter (for category 1)
 *              2 meters (for category 2), etc.
 *
 * The format and coefficients above would be used to generate the
 * following statement in creation of the format appropriate category
 * string for category "num":
 *
 *   sprintf(buff,"Elevation: %.2f to %.2f feet", num*5.0+1000, num*5.0*1005)
 *
 * Note: while both the format and coefficent lins must be present
 *       a blank line for the fmt will effectively suppress automatic
 *       label generation
 *
 * Note: quant rules of Categories structures are heavily dependant
 * on the fact that rules are stored in the same order they are entered.
 * since i-th rule and i-th label are entered at the same time, we
 * know that i-th rule maps fp range to i, thus we know for sure
 * that cats.labels[i] corresponds to i-th quant rule
 *
 **********************************************************************
 *
 *  G_read_[raster]_cats (name, mapset, pcats)
 *      char *name                   name of cell file
 *      char *mapset                 mapset that cell file belongs to
 *      struct Categories *pcats     structure to hold category info
 *
 *  Reads the category information associated with cell file "name"
 *  in mapset "mapset" into the structure "pcats".
 *
 *  returns:    0  if successful
 *             -1  on fail
 *
 *  note:   a warning message is printed if the file is
 *          "missing" or "invalid".
 **********************************************************************
 *
 *  G_copy_raster_cats (pcats_to, pcats_from)
 *      struct Categories *pcats_to, *pcats_from
 *
 *  Allocates NEW space for quant rules and labels and copies
 *  all info from "from" cats to "to" cats
 *
 *  returns:    0  if successful
 *             -1  on fail
 *
 **********************************************************************
 *
 *  G_read_vector_cats (name, mapset, pcats)
 *      char *name                   name of vector file
 *      char *mapset                 mapset that vector file belongs to
 *      struct Categories *pcats     structure to hold category info
 *
 *
 *  returns:    0  if successful
 *             -1  on fail
 *
 *  note:   a warning message is printed if the file is
 *          "missing" or "invalid".
 **********************************************************************
 * Returns pointer to a string describing category.
 **********************************************************************
 *
 *  G_number_of_cats(name, mapset)
 *  returns the largest category number in the map.
 *  -1 on error
 *  WARING: do not use for fp maps!
 **********************************************************************
 *
 * char *
 * G_get_c/f/d_raster_cat (num, pcats)
 *      [F/D]CELL *val               pointer to cell value
 *      struct Categories *pcats     structure to hold category info
 *
 * Returns pointer to a string describing category.
 *
 **********************************************************************
 *
 * char *
 * G_get_raster_cat (val, pcats, data_type)
 *      void *val               pointer to cell value
 *      struct Categories *pcats     structure to hold category info
 *      RASTER_MAP_TYPE data_type    type of raster cell
 *
 * Returns pointer to a string describing category.
 *
 **********************************************************************
 *
 * char *
 * G_get_ith_c/f/d_raster_cat (pcats, i, rast1, rast2)
 *      [F/D]CELL *rast1, *rast2      cat range
 *      struct Categories *pcats     structure to hold category info
 *
 * Returns pointer to a string describing category.
 *
 **********************************************************************
 *
 * int
 * G_number_of_raster_cats (pcats)
 *      struct Categories *pcats     structure to hold category info
 *
 * Returns pcats->ncats number of labels
 *
 **********************************************************************
 *
 * char *
 * G_get_ith_raster_cat (pcats, i, rast1, rast2, data_type)
 *      void *rast1, *rast2      cat range
 *      struct Categories *pcats     structure to hold category info
 *      RASTER_MAP_TYPE data_type    type of raster cell
 *
 * Returns pointer to a string describing category.
 *
 **********************************************************************
 *
 * char *
 * G_get_[raster]_cats_title (pcats)
 *      struct Categories *pcats     structure to hold category info
 *
 * Returns pointer to a string with title
 *
 **********************************************************************
 *
 * G_init_cats (ncats, title, pcats)
 *      CELL ncats                   number of categories
 *      char *title                  cell title
 *      struct Categories *pcats     structure to hold category info
 *
 * Initializes the cats structure for subsequent calls to G_set_cat()
 **********************************************************************
 *
 * G_unmark_raster_cats (pcats)
 *      struct Categories *pcats     structure to hold category info
 *
 * initialize cats.marks: the statistics of how many values of map
 * have each label
 *
 **********************************************************************
 *
 * G_rewind_raster_cats (pcats)
 *      struct Categories *pcats     structure to hold category info
 *
 * after calll to this function G_get_next_marked_raster_cat() returns
 * rhe first marked cat label.
 *
 **********************************************************************
 *
 * char* G_get_next_marked_raster_cat(pcats, rast1, rast2, stats, data_type)
 *    struct Categories *pcats     structure to hold category info
 *    void *rast1, *rast2;         pointers to raster range
 *    long *stats;
 *    RASTER_MAP_TYPE  data_type
 *
 *    returns the next marked label.
 *    NULL if none found
 *
 **********************************************************************
 *
 * char* G_get_next_marked_f/d/craster_cat(pcats, rast1, rast2, stats)
 *    struct Categories *pcats     structure to hold category info
 *    [D/F]CELL *rast1, *rast2;    pointers to raster range
 *    long *stats;
 *
 *    returns the next marked label.
 *    NULL if none found
 *
 **********************************************************************
 *
 * G_mark_raster_cats (rast_row, ncols, pcats, data_type)
 *      void *raster_row;            raster row to update stats
 *      struct Categories *pcats     structure to hold category info
 *      RASTER_MAP_TYPE data_type;
 * Finds the index of label for each raster cell in a row, and
 * increases pcats->marks[index]
 * Note: if there are no explicit cats: only rules for cats, no
 * marking is done.
 *
 **********************************************************************
 *
 * G_mark_c/d/f_raster_cats (rast_row, ncols, pcats)
 *      int ncols;
 *      [D?F]CELL *raster_row;            raster row to update stats
 *      struct Categories *pcats     structure to hold category info
 *
 * Finds the index of label for each raster cell in a row, and
 * increases pcats->marks[index]
 *
 **********************************************************************
 *
 * G_init_raster_cats (title, pcats)
 *      char *title                  cell title
 *      struct Categories *pcats     structure to hold category info
 *
 * Initializes the cats structure for subsequent calls to G_set_cat()
 *
 **********************************************************************
 *
 * G_set_[raster]_cats_fmt (fmt, m1, a1, m2, a2, pcats)
 *      char *fmt                    user form of the equation format
 *      float m1,a1,m2,a2            coefficients
 *      struct Categories *pcats     structure to hold category info
 *
 * configures the cats structure for the equation. Must be called
 * after G_init_cats().
 *
 **********************************************************************
 *
 * G_set_[raster]_cats_title (title, pcats)
 *      char *title                  cell file title
 *      struct Categories *pcats     structure holding category info
 *
 * Store title as cell file in cats structure
 * Returns nothing.
 *
 **********************************************************************
 *
 * G_set_cat (num, label, pcats)
 *      CELL num                     category number
 *      char *label                  category label
 *      struct Categories *pcats     structure to hold category info
 *
 * Adds the string buff to represent category "num" in category structure
 * pcats.
 *
 * Returns: 0 is cat is null value -1 too many cats, 1 ok.
 *
 **********************************************************************
 *
 * G_set_[f/d/c]_raster_cat (&val1, &val2, label, pcats)
 *      [D/F]CELL *val1, *val2;      pointers to raster values
 *      char *label                  category label
 *      struct Categories *pcats     structure to hold category info
 *
 * Adds the label for range val1 through val2 in category structure
 * pcats.
 *
 * Returns: 0 if cat is null value -1 too many cats, 1 ok.
 *
 **********************************************************************
 *
 * G_set_raster_cat (val1, val2, label, pcats, data_type)
 *      void *val1, *val2;           pointers to raster values
 *      char *label                  category label
 *      struct Categories *pcats     structure to hold category info
 *      RASTER_MAP_TYPE data_type    type of raster cell
 *
 * Adds the label for range val1 through val2 in category structure
 * pcats.
 *
 * Returns: 0 if cat is null value -1 too many cats, 1 ok.
 *
 **********************************************************************
 *
 *  G_write_[raster]_cats (name, pcats)
 *      char *name                   name of cell file
 *      struct Categories *pcats     structure holding category info
 *
 *  Writes the category information associated with cell file "name"
 *  into current mapset from the structure "pcats".
 *
 *   returns:    1  if successful
 *              -1  on fail
 **********************************************************************
 *
 *  G_write_vector_cats (name, pcats)
 *      char *name                   name of vector file
 *      struct Categories *pcats     structure holding category info
 *
 *  Writes the category information associated with vector file "name"
 *  into current mapset from the structure "pcats".
 *
 *   returns:    1  if successful
 *              -1  on fail
 **********************************************************************
 *
 * G_free_[raster]_cats (pcats)
 *      struct Categories *pcats     structure holding category info
 *
 * Releases memory allocated for the cats structure
 **********************************************************************/

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <vector>
#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"
#include <gis/raster_metadata.h>

static void get_cond(const char *&format, std::string &label, DCELL value);
static bool get_fmt(const char *&format, int &index, int &precision);
static CELL read_cats(const char *element, char *name, char *mapset,
                      struct Categories *cats, int full);
static int write_cats(const char *element, char *name, struct Categories *cats);

/*!
 * \brief read raster category file
 *
 * The category file for raster file
 * <b>name</b> in <b>mapset</b> is read into the <b>cats</b> structure. If
 * there is an error reading the category file, a diagnostic message is printed
 * and -1 is returned. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param mapset
 *  \param cats
 *  \return int
 */

int G_read_cats (
    char *name ,
    char *mapset ,
    struct Categories *pcats )
{
    return G_read_raster_cats (name, mapset, pcats);
}


/*!
 * \brief
 *
 * Is the same as existing G_read_cats()
 *
 *  \param name
 *  \param mapset
 *  \param pcats
 *  \return int
 */

int G_read_raster_cats (
    char *name ,
    char *mapset ,
    struct Categories *pcats )
{
    const char *type;

    switch (read_cats("cats", name, mapset, pcats, 1))
    {
    case -2:
	    type = "missing";
	    break;
    case -1:
	    type = "invalid";
	    break;
    default:
	    return 0;
    }

    G_warning (_("category support for [%s] in mapset [%s] %s"),
		    name, mapset ? mapset : "", type);
    return -1;
}


/*!
 * \brief read vector category file
 *
 * The category file for vector file
 * <b>name</b> in <b>mapset</b> is read into the <b>cats</b> structure. If
 * there is an error reading the category file, a diagnostic message is printed
 * and -1 is returned. Otherwise, 0 is returned.
 *
 *  \param name
 *  \param mapset
 *  \param cats
 *  \return int
 */

int G_read_vector_cats (
    char *name ,
    char *mapset ,
    struct Categories *pcats )
{
    const char *type;

    switch (read_cats("dig_cats", name, mapset, pcats, 1))
    {
    case -2:
	    type = "missing";
	    break;
    case -1:
	    type = "invalid";
	    break;
    default:
	    return 0;
    }

    G_warning (_("category support for vector file [%s] in mapset [%s] %s"),
		    name, mapset ? mapset : "", type);
    return -1;
}

CELL G_number_of_cats (
    char *name ,
    char *mapset)
{
    struct Range range;
    CELL min, max;

    /* return the max category number */
    if(G_read_range(name, mapset, &range) < 0)
	return -1;
    G_get_range_min_max(&range, &min, &max);
    if(G_is_c_null_value(&max)) max = 0;
    return max;
}

static int read_category(char *line, bool floating, struct Categories *cats)
{
    char *entry = line + std::strspn(line, " \t\r");
    if (!*entry || *entry == '#')
        return 0;

    char *end;
    DCELL low = std::strtod(entry, &end);
    if (end == entry || std::isnan(low))
        return -1;

    DCELL high = low;
    char *label = end;
    if (*end == ':')
    {
        label = end + 1;
        /* For floating-point maps, try to read a range of data. */
        if (floating)
        {
            const DCELL bound = std::strtod(label, &end);
            if (end != label && *end == ':' && !std::isnan(bound))
            {
                high = bound;
                label = end + 1;
            }
        }
    }
    else if (label[std::strspn(label, " \t\r")])
        return -1;

    return G_set_d_raster_cat(&low, &high, label, cats);
}

static bool read_cats_line(char *line, int size, FILE *file)
{
    if (!G_getl(line, size, file))
        return false;
    // Text files written on Windows can retain CR when read on Unix.
    const std::size_t length = std::strlen(line);
    if (length && line[length - 1] == '\r')
        line[length - 1] = '\0';
    return true;
}

static FILE *open_cats(const char *element, const char *name, const char *mapset,
                       std::string &filename, std::string &owner)
{
    const char *qualifier = gis_mapset_separator(name);
    owner = mapset && *mapset ? mapset : qualifier ? qualifier + 1 : "";
    filename = gis_raster_name(name, owner.c_str());
    if (filename.empty())
        return nullptr;
    if (owner.empty())
    {
        std::string directory(element);
        if (const char *found = G_find_file2(directory.data(), filename.data(), nullptr))
            owner = found;
        else
            return nullptr;
    }
    return gis_open_mapset_file(element, filename.c_str(), owner.c_str());
}

static CELL read_cats(const char *element, char *name, char *mapset,
                      struct Categories *cats, int full)
{
    std::string filename, owner;
    FILE *file = open_cats(element, name, mapset, filename, owner);
    if (!file)
        return -2;

    /* Read the number of categories. */
    char line[1024];
    long num = -1;
    bool old = false;
    if (!read_cats_line(line, sizeof line, file))
    {
        fclose(file);
        return -1;
    }
    if (sscanf(line, "# %ld", &num) != 1)
        old = sscanf(line, "%ld", &num) == 1;

    if (!full)
    {
        if (fclose(file) != 0)
            return -1;
        /* Negative header counts are corrected to zero. */
        return num < 0 ? 0 : static_cast<CELL>(num);
    }

    /* Read the title for the file. */
    if (!read_cats_line(line, sizeof line, file))
    {
        fclose(file);
        return -1;
    }
    G_strip(line);
    /* G_ascii_check(line); */

    struct Categories parsed;
    G_init_raster_cats(line, &parsed);
    if (num >= 0 && num <= std::numeric_limits<CELL>::max())
        parsed.num = static_cast<CELL>(num);

    bool valid = true;
    if (!old)
    {
        char format[sizeof line];
        float m1, a1, m2, a2;
        /* The line after the format contains the equation coefficients. */
        valid = read_cats_line(format, sizeof format, file) && read_cats_line(line, sizeof line, file) &&
                sscanf(line, "%f %f %f %f", &m1, &a1, &m2, &a2) == 4;
        if (valid)
            G_set_raster_cats_fmt(format, m1, a1, m2, a2, &parsed);
    }

    /* Read all category names. */
    const bool floating = !old && std::strncmp(element, "dig", 3) != 0 &&
        gis_raster_map_type(filename.c_str(), owner.c_str()) != CELL_TYPE;
    CELL category = 0;
    while (valid && read_cats_line(line, sizeof line, file))
    {
        if (old)
            valid = G_set_cat(category++, line, &parsed) >= 0;
        else
            valid = read_category(line, floating, &parsed) >= 0;
    }

    const bool read_ok = !ferror(file);
    const int closed = fclose(file);
    if (!valid || !read_ok || closed != 0)
    {
        G_free_raster_cats(&parsed);
        return -1;
    }

    *cats = parsed;
    return 0;
}

CELL G_internal_read_cats(char *element, char *name, char *mapset,
                  struct Categories *cats, int full)
{
    return read_cats(element, name, mapset, cats, full);
}

/*!
 * \brief  get title from category structure struct
 *
 * Map layers store a one-line title in the category structure
 * as well. This routine returns a pointer to the title contained in the
 * <b>cats</b> structure.  A legal pointer is always returned. If the map
 * layer does not have a title, then a pointer to the empty string "" is
 * returned.
 *
 *  \param cats
 *  \return char *
 */

char *G_get_cats_title (struct Categories *pcats)
{
   return G_get_raster_cats_title (pcats);
}


/*!
 * \brief get raster cats title
 *
 * Returns pointer to a string with title.
 *
 *  \param pcats
 *  \return char *
 */

char *G_get_raster_cats_title (struct Categories *pcats)
{
    static char none[] = "";
    return pcats->title ? pcats->title : none;
}


/*!
 * \brief get a category label
 *
 * This routine looks up category <b>n</b> in the <b>cats</b>
 * structure and returns a pointer to a string which is the label for the
 * category. A legal pointer is always returned. If the category does not exist
 * in <b>cats,</b> then a pointer to the empty string "" is returned.
 * <b>Warning.</b> The pointer that is returned points to a hidden static
 * buffer. Successive calls to G_get_cat( ) overwrite this buffer.
 *
 *  \param n
 *  \param cats
 *  \return char *
 */

char *G_get_cat (CELL num, struct Categories *pcats)
{
    CELL tmp=num;
    return G_get_c_raster_cat(&tmp, pcats);
}


/*!
 * \brief
 *
 * given a CELL value <em>val</em> Returns pointer to a string describing
 * category.
 *
 *  \param val
 *  \param pcats
 *  \return char *
 */

char *G_get_c_raster_cat ( CELL *rast, struct Categories *pcats)
{
    return G_get_raster_cat(rast, pcats, CELL_TYPE);
}


/*!
 * \brief
 *
 * given a FCELL value <em>val</em> Returns pointer to a string
 * describing category.
 *
 *  \param val
 *  \param pcats
 *  \return char *
 */

char *G_get_f_raster_cat (
    FCELL *rast,
    struct Categories *pcats )
{
    return G_get_raster_cat(rast, pcats, FCELL_TYPE);
}


/*!
 * \brief
 *
 * given a DCELL value <em>val</em> Returns pointer to a string
 * describing category.
 *
 *  \param val
 *  \param pcats
 *  \return char *
 */

char *G_get_d_raster_cat (
    DCELL *rast,
    struct Categories *pcats)
{
    return G_get_raster_cat(rast, pcats, DCELL_TYPE);
}


/*!
 * \brief
 *
 *  given a raster value <em>val</em> of type <em>data_type</em> Returns pointer to a string
 *  describing category.
 *
 *  \param val
 *  \param pcats
 *  \param data_type
 *  \return char *
 */

char *G_get_raster_cat(void *rast, struct Categories *pcats,
                       RASTER_MAP_TYPE data_type)
{
    static thread_local std::string label;
    if (G_is_null_value(rast, data_type))
    {
        label = "no data";
        return label.data();
    }

    /* First search the list of labels. */
    label.clear();
    const DCELL value = G_get_raster_value_d(rast, data_type);
    const CELL index = G_quant_get_cell_value(&pcats->q, value);
    /* DEBUG fprintf(stderr, "val %lf found i %d\n", value, index); */
    if (index >= 0 && index < pcats->ncats)
        return pcats->labels[index] ? pcats->labels[index] : label.data();

    /* Generate the label. */
    const char *format = pcats->fmt;
    if (!format)
        return label.data();

    const float coefficients[] = {
        static_cast<float>(value) * pcats->m1 + pcats->a1,
        static_cast<float>(value) * pcats->m2 + pcats->a2
    };
    while (*format)
    {
        if (*format != '$')
            label += *format++;
        else
        {
            ++format;
            if (*format == '$')
                label += *format++;
            else if (*format == '?')
            {
                ++format;
                get_cond(format, label, value);
            }
            else
            {
                int coefficient, precision;
                if (get_fmt(format, coefficient, precision))
                {
                    char number[1024];
                    snprintf(number, sizeof number, "%.*f", precision,
                             coefficients[coefficient]);
                    label += number;
                }
                else
                    label += '$';
            }
        }
    }
    return label.data();
}

/*!
 * \brief
 *
 * Sets marks
 * for all categories to 0. This initializes Categories structure for subsequest
 * calls to G_mark_raster_cats (rast_row,...) for each row of data, where
 * non-zero mark for i-th label means that some of the cells in rast_row are
 * labeled with i-th label and fall into i-th data range.
 * These marks help determine from the Categories structure which labels were
 * used and which weren't.
 *
 *  \param pcats
 *  \return int
 */

int G_unmark_raster_cats (
      struct Categories *pcats)    /* structure to hold category info */
{
      int i;
      for(i=0; i<pcats->ncats; i++)
	 pcats->marks[i] = 0;
      return 0;
}


/*!
 * \brief
 *
 * Looks up the category label for each raster value in
 * the <em>rast_row</em> and updates the marks for labels found.
 * NOTE: non-zero mark for i-th label stores the number of of raster cells read
 * so far which are labeled with i-th label and fall into i-th data range.
 *
 *  \param rast_row
 *  \param ncols
 *  \param pcats
 *  \return int
 */

int G_mark_c_raster_cats (
      CELL *rast_row,            /* raster row to update stats */
      int ncols,
      struct Categories *pcats)    /* structure to hold category info */
{
      G_mark_raster_cats (rast_row, ncols, pcats, CELL_TYPE);
      return 0;
}


/*!
 * \brief
 *
 * Looks up the category label for each raster value in
 * the <em>rast_row</em> and updates the marks for labels found.
 * NOTE: non-zero mark for i-th label stores the number of of raster cells read
 * so far which are labeled with i-th label and fall into i-th data range.
 *
 *  \param rast_row
 *  \param ncols
 *  \param pcats
 *  \return int
 */

int G_mark_f_raster_cats (
      FCELL *rast_row,            /* raster row to update stats */
      int ncols,
      struct Categories *pcats)    /* structure to hold category info */
{
      G_mark_raster_cats (rast_row, ncols, pcats, FCELL_TYPE);
      return 0;
}


/*!
 * \brief
 *
 * Looks up the category label for each raster value in
 * the <em>rast_row</em> and updates the marks for labels found.
 * NOTE: non-zero mark for i-th label stores the number of of raster cells read
 * so far which are labeled with i-th label and fall into i-th data range.
 *
 *  \param rast_row
 *  \param ncols
 *  \param pcats
 *  \return int
 */

int G_mark_d_raster_cats (
      DCELL *rast_row,            /* raster row to update stats */
      int ncols,
      struct Categories *pcats)    /* structure to hold category info */
{
      G_mark_raster_cats (rast_row, ncols, pcats, DCELL_TYPE);
      return 0;
}


/*!
 * \brief
 *
 * Looks up the category
 * label for each raster value in the <em>rast_row</em> (row of raster cell value)
 * and updates the marks for labels found.
 * NOTE: non-zero mark for i-th label stores the number of of raster cells read
 * so far which are labeled with i-th label and fall into i-th data range.
 *
 *  \param rast_row
 *  \param ncols
 *  \param pcats
 *  \param data_type
 *  \return int
 */

int G_mark_raster_cats (
      void *rast_row,            /* raster row to update stats */
      int ncols,
      struct Categories *pcats,    /* structure to hold category info */
      RASTER_MAP_TYPE data_type)
{
    const int cell_size = G_raster_size(data_type);
    for (; ncols > 0; --ncols, rast_row = G_incr_void_ptr(rast_row, cell_size))
    {
        const CELL index = G_quant_get_cell_value(
            &pcats->q, G_get_raster_value_d(rast_row, data_type));
        if (G_is_c_null_value(&index))
            continue;
        if (index < 0 || index >= pcats->ncats)
            return -1;
        ++pcats->marks[index];
    }
    return 1;
}


/*!
 * \brief
 *
 * after call to
 * this function G_get_next_marked_raster_cat() returns the first marked
 * cat label.
 *
 *  \param pcats
 *  \return int
 */

int G_rewind_raster_cats (struct Categories *pcats)
{
    pcats->last_marked_rule = -1;
      return 0;
}

char *G_get_next_marked_d_raster_cat(
   struct Categories *pcats,    /* structure to hold category info */
   DCELL *rast1,DCELL *rast2,        /* pointers to raster range */
   long *count)
{
    char *descr=NULL;
    int found, i;

    found = 0;
    /* pcats->ncats should be == G_quant_nof_rules(&pcats->q) */
    /* DEBUG
    fprintf (stderr, "last marked %d nrules %d\n", pcats->last_marked_rule, G_quant_nof_rules(&pcats->q));
    */
    for (i = pcats->last_marked_rule + 1; i < G_quant_nof_rules(&pcats->q); i++)
    {
	descr = G_get_ith_d_raster_cat(pcats, i, rast1, rast2);
	/* DEBUG fprintf (stderr, "%d %d\n", i, pcats->marks[i]); */
	if(pcats->marks[i])
	{
	   found = 1;
	   break;
        }
    }

    if(!found) return NULL;

    *count = pcats->marks[i];
    pcats->last_marked_rule = i;
    return descr;
}

char *G_get_next_marked_c_raster_cat(
   struct Categories *pcats,    /* structure to hold category info */
   CELL *rast1,CELL *rast2,        /* pointers to raster range */
   long *count)
{
   return G_get_next_marked_raster_cat(pcats, rast1, rast2, count, CELL_TYPE);
}

char *G_get_next_marked_f_raster_cat(
   struct Categories *pcats,    /* structure to hold category info */
   FCELL *rast1,FCELL *rast2,        /* pointers to raster range */
   long *count)
{
   return G_get_next_marked_raster_cat(pcats, rast1, rast2, count, FCELL_TYPE);
}

char *G_get_next_marked_raster_cat(
   struct Categories *pcats,    /* structure to hold category info */
   void *rast1,void *rast2,        /* pointers to raster range */
   long *count,
   RASTER_MAP_TYPE data_type)
{
    DCELL val1, val2;
    char *lab;

    lab = G_get_next_marked_d_raster_cat(pcats, &val1, &val2, count);
    if (!lab)
        return nullptr;
    G_set_raster_value_d(rast1, val1, data_type);
    G_set_raster_value_d(rast2, val2, data_type);
    return lab;
}

static bool get_fmt(const char *&format, int &index, int &precision)
{
    if (*format != '1' && *format != '2')
        return false;
    index = *format++ - '1';

    precision = 0;
    if (*format == '.')
    {
        ++format;
        while (*format >= '0' && *format <= '9')
        {
            precision = std::min(precision * 10 + *format - '0', 1023);
            ++format;
        }
    }
    return true;
}

static void get_cond(const char *&format, std::string &label, DCELL value)
{
    // The first branch applies to values other than one. The second is
    // optional and applies only to one.
    const char *plural = format;
    format += std::strcspn(format, "$");
    if (value != 1.0)
        label.append(plural, format - plural);
    if (*format == '$')
    {
        const char *singular = ++format;
        format += std::strcspn(format, "$");
        if (value == 1.0)
            label.append(singular, format - singular);
        if (*format == '$')
            ++format;
    }
}

/*!
 * \brief set a category label
 *
 * The <b>label</b> is copied into the <b>cats</b> structure
 * for category <b>n.</b>
 *
 *  \param n
 *  \param label
 *  \param cats
 *  \return int
 */

int G_set_cat (
    CELL num ,
    char *label ,
    struct Categories *pcats )
{
    CELL tmp=num;
    return G_set_c_raster_cat(&tmp, &tmp, label, pcats);
}


/*!
 * \brief
 *
 * Adds the label for range <em>rast1</em> through <em>rast2</em> in
 * category structure <em>pcats</em>.
 *
 *  \param rast1
 *  \param rast2
 *  \param pcats
 *  \return int
 */

int G_set_c_raster_cat (
    CELL *rast1,CELL *rast2,
    char *label ,
    struct Categories *pcats )
{
    return G_set_raster_cat (rast1, rast2, label, pcats, CELL_TYPE);
}


/*!
 * \brief
 *
 * Adds the label for range <em>rast1</em> through <em>rast2</em>
 * in category structure <em>pcats</em>.
 *
 *  \param rast1
 *  \param rast2
 *  \param pcats
 *  \return int
 */

int G_set_f_raster_cat (
    FCELL *rast1,FCELL *rast2,
    char *label ,
    struct Categories *pcats)
{
    return G_set_raster_cat (rast1, rast2, label, pcats, FCELL_TYPE);
}


/*!
 * \brief
 *
 * Adds the label for range <em>rast1</em> through <em>rast2</em>
 * in category structure <em>pcats</em>.
 *
 *  \param rast1
 *  \param rast2
 *  \param pcats
 *  \return int
 */

int G_set_d_raster_cat(DCELL *rast1, DCELL *rast2, char *label,
                       struct Categories *pcats)
{
    /* DEBUG fprintf(stderr,"G_set_d_raster_cat(rast1 = %p,rast2 = %p,label = '%s',pcats = %p)\n",
       rast1,rast2,label,pcats); */
    if (G_is_d_null_value(rast1) || G_is_d_null_value(rast2))
        return 0;
    if (std::isnan(*rast1) || std::isnan(*rast2))
        return -1;

    /* DEBUG fprintf(stderr, "G_set_d_raster_cat(): adding quant rule: %f %f %d %d\n", *rast1, *rast2, pcats->ncats, pcats->ncats); */
    /* When resetting a label for an existing range, replace it. Keeping both
       rules gives the same lookup result but wastes memory and writes unused
       rules to the category file. A range may be specified in either order. */
    const DCELL low = std::min(*rast1, *rast2);
    const DCELL high = std::max(*rast1, *rast2);
    int index = 0;
    for (; index < pcats->ncats; ++index)
    {
        const struct Quant_table &rule = pcats->q.table[index];
        if (rule.dLow == low && rule.dHigh == high)
            break;
    }

    if (index == pcats->ncats)
    {
        /* No rule for this range yet. */
        /* DEBUG fprintf(stderr, "G_set_d_raster_cat(): New rule: adding %d %p\n", index, pcats->labels); */
        if (pcats->nalloc == pcats->ncats)
        {
            /* The allocation API takes an int byte count. Check both arrays. */
            constexpr int grow_by = 256;
            constexpr int element_size = static_cast<int>(std::max(sizeof(char *), sizeof(int)));
            if (pcats->nalloc > std::numeric_limits<int>::max() / element_size - grow_by)
                return -1;
            const int capacity = pcats->nalloc + grow_by;

            /* DEBUG fprintf(stderr, "G_set_d_raster_cat(): allocating %d labels(%zu)\n", capacity, capacity * sizeof(char *)); */
            /* DEBUG fprintf(stderr, "G_set_d_raster_cat(): reallocating labels %p and marks %p\n", pcats->labels, pcats->marks); */
            pcats->labels = static_cast<char **>(G_realloc(pcats->labels, capacity * static_cast<int>(sizeof(char *))));
            pcats->marks = static_cast<int *>(G_realloc(pcats->marks, capacity * static_cast<int>(sizeof(int))));
            pcats->nalloc = capacity;
        }
        G_quant_add_rule(&pcats->q, low, high, index, index);
        pcats->labels[index] = nullptr;
        pcats->marks[index] = 0;
        ++pcats->ncats;
    }

    /* DEBUG fprintf(stderr, "G_set_d_raster_cat(): store label\n"); */
    char *copy = G_store(label ? label : "");
    G_newlines_to_spaces(copy);
    G_strip(copy);
    G_free(pcats->labels[index]);
    pcats->labels[index] = copy;

    /* DEBUG fprintf(stderr, "%d %s\n", index, pcats->labels[index]); */
    /* Update cats.num for compatibility with older raster programs (Olga). */
    if (high > pcats->num && high <= std::numeric_limits<CELL>::max())
        pcats->num = static_cast<CELL>(high);
    /* DEBUG fprintf(stderr,"G_set_d_raster_cat(): done\n"); */
    /* DEBUG fflush(stderr); */
    return 1;
}

/*!
 * \brief
 *
 * Adds the label for range <em>rast1</em> through <em>rast2</em> in category structure <em>pcats</em>.
 *
 *  \param rast1
 *  \param rast2
 *  \param pcats
 *  \param data_type
 *  \return int
 */

int G_set_raster_cat (
    void *rast1,void *rast2,
    char *label ,
    struct Categories *pcats ,
    RASTER_MAP_TYPE data_type)
{
    DCELL val1, val2;

    val1 = G_get_raster_value_d(rast1, data_type);
    val2 = G_get_raster_value_d(rast2, data_type);
    return G_set_d_raster_cat (&val1, &val2, label, pcats);
}


/*!
 * \brief write raster category file
 *
 * Writes the category file for the raster file <b>name</b> in
 * the current mapset from the <b>cats</b> structure.
 * Returns 1 if successful. Otherwise, -1 is returned (no diagnostic is
 * printed).
 *
 *  \param name
 *  \param cats
 *  \return int
 */

int G_write_cats ( char *name , struct Categories *cats )
{
    return write_cats("cats", name, cats);
}


/*!
 * \brief
 *
 * Same as existing G_write_cats()
 *
 *  \param name
 *  \param pcats
 *  \return int
 */

int G_write_raster_cats ( char *name , struct Categories *cats )
{
    return write_cats("cats", name, cats);
}


/*!
 * \brief write
 *       vector category file
 *
 * Writes the category file for the vector file
 * <b>name</b> in the current mapset from the <b>cats</b> structure.
 * Returns 1 if successful. Otherwise, -1 is returned (no diagnostic is
 * printed).
 *
 *  \param name
 *  \param cats
 *  \return int
 */

int G_write_vector_cats ( char *name , struct Categories *cats )
{
    return write_cats("dig_cats", name, cats);
}

static int write_cats(const char *element, char *name, struct Categories *cats)
{
    const char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (filename.empty())
        return -1;

    /* DEBUG fprintf(stderr,"G_internal_write_cats(*element = '%s', name = '%s', cats = %p\n",element,name,cats); */
    FILE *file = gis_create_mapset_file(element, filename.c_str());
    if (!file)
        return -1;

    /* If the map is integer or a vector map, sort labels. */
    const bool floating = std::strncmp(element, "dig", 3) != 0 &&
        gis_raster_map_type(filename.c_str(), mapset) != CELL_TYPE;
    /* DEBUG fprintf(stderr,"G_internal_write_cats(): fp_map = %d\n",floating); */
    if (!floating)
        G_sort_cats(cats);

    /* Write # cats. The # marks the 3.0 format or later. */
    fprintf(file, "# %ld categories\n", static_cast<long>(cats->num));
    /* Title. */
    fprintf(file, "%s\n", cats->title ? cats->title : "");
    /* Write format and coefficients. */
    fprintf(file, "%s\n", cats->fmt ? cats->fmt : "");
    fprintf(file, "%.2f %.2f %.2f %.2f\n", cats->m1, cats->a1, cats->m2, cats->a2);

    /* Write the category numbers and labels. */
    for (int i = 0; i < G_quant_nof_rules(&cats->q); ++i)
    {
        DCELL low, high;
        const char *label = G_get_ith_d_raster_cat(cats, i, &low, &high);
        if ((cats->fmt && *cats->fmt) || (label && *label))
        {
            char first[384];
            snprintf(first, sizeof first, "%.10f", low);
            G_trim_decimal(first);
            if (low == high)
                fprintf(file, "%s:%s\n", first, label ? label : "");
            else
            {
                char last[384];
                snprintf(last, sizeof last, "%.10f", high);
                G_trim_decimal(last);
                fprintf(file, "%s:%s:%s\n", first, last, label ? label : "");
            }
        }
    }
    const bool written = !ferror(file);
    const int close_status = fclose(file);
    /* DEBUG fprintf(stderr,"G_internal_write_cats(): done\n"); */
    return written && close_status == 0 ? 1 : -1;
}

int G_internal_write_cats(char *element, char *name, struct Categories *cats)
{
    return write_cats(element, name, cats);
}

/*!
 * \brief
 *
 * Returns i-th description and i-th data range
 * from the list of category descriptions with corresponding data ranges. end
 * points of data interval in <em>rast1</em> and <em>rast2</em>.
 *
 *  \param pcats
 *  \param i
 *  \param rast1
 *  \param rast2
 *  \return char *
 */

char *G_get_ith_d_raster_cat (
     struct Categories *pcats,
     int i,
     DCELL *rast1,DCELL *rast2)
{
     int index;
     if(i < 0 || i >= pcats->ncats)
     {
	 G_set_d_null_value(rast1, 1);
	 G_set_d_null_value(rast2, 1);
         static char empty[] = "";
         return empty;
     }
     G_quant_get_ith_rule(&pcats->q, i, rast1, rast2, &index, &index);
     return pcats->labels[index];
}


/*!
 * \brief
 *
 * Returns i-th description and i-th data range
 * from the list of category descriptions with corresponding data ranges. end
 * points of data interval in <em>rast1</em> and <em>rast2</em>.
 *
 *  \param pcats
 *  \param i
 *  \param rast1
 *  \param rast2
 *  \return char *
 */

char *G_get_ith_f_raster_cat (
     struct Categories *pcats,
     int i,
     void *rast1,void *rast2)
{
     RASTER_MAP_TYPE data_type = FCELL_TYPE;
     char *tmp;
     DCELL val1, val2;
     tmp = G_get_ith_d_raster_cat (pcats, i, &val1, &val2);
     G_set_raster_value_d(rast1, val1, data_type);
     G_set_raster_value_d(rast2, val2, data_type);
     return tmp;
}


/*!
 * \brief
 *
 * Returns i-th description and i-th data range
 * from the list of category descriptions with corresponding data ranges. end
 * points of data interval in <em>rast1</em> and <em>rast2</em>.
 *
 *  \param pcats
 *  \param i
 *  \param rast1
 *  \param rast2
 *  \return char *
 */

char *G_get_ith_c_raster_cat (
     struct Categories *pcats,
     int i,
     void *rast1,void *rast2)
{
     RASTER_MAP_TYPE data_type = CELL_TYPE;
     char *tmp;
     DCELL val1, val2;
     tmp = G_get_ith_d_raster_cat (pcats, i, &val1, &val2);
     G_set_raster_value_d(rast1, val1, data_type);
     G_set_raster_value_d(rast2, val2, data_type);
     return tmp;
}


/*!
 * \brief
 *
 * Returns i-th
 * description and i-th data range from the list of category descriptions with
 * corresponding data ranges. Stores end points of data interval in <em>rast1</em>
 * and <em>rast2</em> (after converting them to <em>data_type</em>.
 *
 *  \param pcats
 *  \param i
 *  \param rast1
 *  \param rast2
 *  \param data_type
 *  \return char *
 */

char *
G_get_ith_raster_cat (struct Categories *pcats, int i, void *rast1, void *rast2, RASTER_MAP_TYPE data_type)
{
     char *tmp;
     DCELL val1, val2;
     tmp = G_get_ith_d_raster_cat (pcats, i, &val1, &val2);
     G_set_raster_value_d(rast1, val1, data_type);
     G_set_raster_value_d(rast2, val2, data_type);
     return tmp;
}


/*!
 * \brief initialize category structure
 *
 * To construct a new category file, the
 * structure must first be initialized.  This routine initializes the
 * <b>cats</b> structure, and copies the <b>title</b> into the structure.
 * The number of categories is set initially to <b>n.</b>
 * For example:
  \code
    struct Categories cats;
    G_init_cats ( (CELL)0, "", &cats);
  \endcode
 *
 *  \param n
 *  \param title
 *  \param cats
 *  \return int
 */

int G_init_cats (
    CELL num,
    char *title,
    struct Categories *pcats)
{
    G_init_raster_cats (title, pcats);
    pcats->num = num;
      return 0;
}


/*!
 * \brief
 *
 * Same as existing G_init_raster_cats() only ncats argument is
 * missign. ncats has no meaning in new Categories structure and only stores
 * (int) largets data value for backwards compatibility.
 *
 *  \param title
 *  \param pcats
 *  \return int
 */

int
G_init_raster_cats (char *title, struct Categories *pcats)
{
    *pcats = {};
    G_set_raster_cats_title(title, pcats);
    pcats->last_marked_rule = -1;
    G_quant_init(&pcats->q);
      return 0;
}


/*!
 * \brief set title in category structure
 *
 * The <b>title</b> is copied into the
 * <b>cats</b> structure.
 *
 *  \param title
 *  \param cats
 *  \return int
 */

int
G_set_cats_title (char *title, struct Categories *pcats)
{
    G_set_raster_cats_title (title, pcats);
      return 0;
}


/*!
 * \brief
 *
 * Same as existing G_set_cats_title()
 *
 *  \param title
 *  \param pcats
 *  \return int
 */

int
G_set_raster_cats_title (char *title, struct Categories *pcats)
{
    char *copy = G_store(title ? title : "");
    G_free(pcats->title);
    pcats->title = copy;
    G_newlines_to_spaces (pcats->title);
    G_strip (pcats->title);
      return 0;
}

int G_set_cats_fmt (char *fmt, double m1, double a1, double m2, double a2, struct Categories *pcats)
{
    G_set_raster_cats_fmt (fmt, m1, a1, m2, a2, pcats);
    return 0;
}


/*!
 * \brief
 *
 * Same as existing G_set_cats_fmt()
 *
 *  \param fmt
 *  \param m1
 *  \param a1
 *  \param m2
 *  \param a2
 *  \param pcats
 *  \return int
 */

int G_set_raster_cats_fmt (char *fmt, double m1, double a1, double m2, double a2, struct Categories *pcats)
{
    pcats->m1 = m1;
    pcats->a1 = a1;
    pcats->m2 = m2;
    pcats->a2 = a2;

    char *copy = G_store(fmt ? fmt : "");
    G_free(pcats->fmt);
    pcats->fmt = copy;
    G_newlines_to_spaces (pcats->fmt);
    G_strip(pcats->fmt);
    return 0;
}


/*!
 * \brief free category structure memory
 *
 * Frees memory allocated by<i>G_read_cats, G_init_cats</i>
 * and<i>G_set_cat.</i>
 *
 *  \param cats
 *  \return int
 */

int G_free_cats (struct Categories *pcats)
{
    G_free_raster_cats (pcats);
    return 0;
}


/*!
 * \brief
 *
 * Same as existing G_free_cats()
 *
 *  \param pcats
 *  \return int
 */

int G_free_raster_cats (struct Categories *pcats)
{
    int i;

    if (pcats->title != NULL)
    {
	free (pcats->title);
	pcats->title = NULL;
    }
    if (pcats->fmt != NULL)
    {
	free (pcats->fmt);
	pcats->fmt = NULL;
    }
    if (pcats->ncats > 0)
    {
	for (i = 0; i < pcats->ncats; i++)
	    if (pcats->labels[i] != NULL)
		free (pcats->labels[i]);
	free (pcats->labels);
	free (pcats->marks);
	pcats->labels = NULL;
        pcats->marks = NULL;
    }
    G_quant_free (&pcats->q);
    pcats->ncats = 0;
    pcats->nalloc = 0;
    return 0;
}


/*!
 * \brief
 *
 * Allocates NEW space for quant rules and labels n
 * <em>pcats_to</em> and copies all info from <em>pcats_from</em> cats to <em>pcats_to</em> cats.
 * returns:
 * 0 if successful
 * -1 on fail
 *
 *  \param pcats_to
 *  \param pcats_from
 *  \return int
 */

int G_copy_raster_cats(struct Categories *pcats_to, struct Categories *pcats_from)
{
    if (pcats_to == pcats_from)
        return 0;
    G_init_raster_cats(pcats_from->title, pcats_to);
    if (pcats_from->fmt)
        G_set_raster_cats_fmt(pcats_from->fmt, pcats_from->m1, pcats_from->a1,
                              pcats_from->m2, pcats_from->a2, pcats_to);

    for (int i = 0; i < pcats_from->ncats; ++i)
    {
        DCELL low, high;
        char *label = G_get_ith_d_raster_cat(pcats_from, i, &low, &high);
        if (G_set_d_raster_cat(&low, &high, label, pcats_to) < 0)
        {
            G_free_raster_cats(pcats_to);
            return -1;
        }
        pcats_to->marks[i] = pcats_from->marks[i];
    }
    pcats_to->num = pcats_from->num;
    return 0;
}

int G_number_of_raster_cats(struct Categories *pcats)
{
    return pcats->ncats;
}

int G_sort_cats(struct Categories *pcats)
{
    if (pcats->ncats <= 1)
        return -1;

    /* DEBUG fprintf(stderr,"G_sort_cats(): preparing sorted category indexes\n"); */
    std::vector<int> indexes(pcats->ncats);
    std::iota(indexes.begin(), indexes.end(), 0);
    std::stable_sort(indexes.begin(), indexes.end(), [pcats](int left, int right) {
        return pcats->q.table[left].dLow < pcats->q.table[right].dLow;
    });

    struct Categories sorted;
    G_init_raster_cats(pcats->title, &sorted);
    if (pcats->fmt)
        G_set_raster_cats_fmt(pcats->fmt, pcats->m1, pcats->a1,
                              pcats->m2, pcats->a2, &sorted);
    for (int index : indexes)
    {
        DCELL low, high;
        char *label = G_get_ith_d_raster_cat(pcats, index, &low, &high);
        /* DEBUG fprintf(stderr,"G_sort_cats(): Write sorted cats, pcats = %p pcats->labels = %p\n",pcats,pcats->labels); */
        if (G_set_d_raster_cat(&low, &high, label, &sorted) < 0)
        {
            G_free_raster_cats(&sorted);
            return -1;
        }
        sorted.marks[sorted.ncats - 1] = pcats->marks[index];
        /* DEBUG fflush(stderr); */
    }
    sorted.num = pcats->num;
    G_free_raster_cats(pcats);
    *pcats = sorted;
    /* DEBUG fprintf(stderr,"G_sort_cats(): Done\n"); */
    /* fflush(stderr); */
    return 0;
}

static char *read_cats_title(const char *element, char *name, char *mapset)
{
    std::string filename, owner;
    char title[1024] = {};
    if (FILE *file = open_cats(element, name, mapset, filename, owner))
    {
        /* Skip the number of categories, then read the title. */
        const bool have_title = read_cats_line(title, sizeof title, file) &&
                                read_cats_line(title, sizeof title, file);
        const int close_status = fclose(file);
        if (have_title && close_status == 0)
            G_strip(title);
        else
            *title = 0;
    }
    return G_store(title);
}

/**************************************************************
 * char *G_get_cell_title (name, mapset)
 *   char *name        name of map file
 *   char *mapset      mapset containing name
 *
 *   returns pointer to string containing cell title. (from cats file)
 *************************************************************/

/*!
 * \brief get raster map title
 *
 * If only the map layer title is needed, it is not necessary to read the
 * entire category file into memory. This routine gets the title for raster file
 * <b>name</b> in <b>mapset</b> directly from the category file, and returns
 * a pointer to the title. A legal pointer is always returned. If the map layer
 * does not have a title, then a pointer to the empty string "" is returned.
 *
 *  \param name
 *  \param mapset
 *  \return char *
 */
char *G_get_cell_title(char *name, char *mapset)
{
    return read_cats_title("cats", name, mapset);
}

/**************************************************************
 * char *G_get_dig_title (name, mapset)
 *   char *name        name of map file
 *   char *mapset      mapset containing name
 *
 *   returns pointer to string containing vector title. (from dig_cats file)
 *************************************************************/
char *G_get_dig_title(char *name, char *mapset)
{
    return read_cats_title("dig_cats", name, mapset);
}

