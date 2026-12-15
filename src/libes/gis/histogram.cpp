#include <cstdlib>
#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"
#include <gis/raster_metadata.h>

using HistogramList = Histogram::Histogram_list;

static FILE *fopen_histogram_new(char *name);
static int cmp(const void *left, const void *right);
static int cmp_count(const void *left, const void *right);

/*!
 * \brief initializes the histogram structure
 *
 * initializes the histogram structure for calls to G_set_histogram()
 * and G_add_histogram()
 * \param  histogram
 * \return int
 */

int G_init_histogram (
    struct Histogram *histogram)
{
    histogram->num = 0;
    histogram->list = NULL;

    return 0;
}

/*!
 * \brief read the histogram information
 *
 *  Reads the histogram information associated with map layer "map"
 *  in mapset "mapset" into the structure "histogram".
 *
 *  note:   a warning message is printed if the file is missing or incorrect
 * \param name: name of map
 * \param mapset: mapset that map belongs to
 * \param histogram: struct for histogram
 * \return 1  if successful,
 *               0  if no histogram file,
 *              -1  on fail
 */

int G_read_histogram(char *name, char *mapset, struct Histogram *histogram)
{
    G_init_histogram(histogram);

    const char *qualifier = gis_mapset_separator(name);
    std::string owner = mapset && *mapset ? mapset : qualifier ? qualifier + 1 : "";
    const std::string filename = gis_raster_name(name, owner.c_str());
    std::string element = gis_raster_misc(filename.c_str());
    char leaf[] = "histogram";
    if (!filename.empty() && owner.empty())
    {
        if (const char *found = G_find_file2(element.data(), leaf, nullptr))
            owner = found;
    }

    if (filename.empty() || owner.empty() || G_legal_filename(owner.data()) == -1 ||
        !gis_path_exists(gis_file_path(element.c_str(), leaf, owner.c_str()).c_str()))
    {
        G_warning(_("Histogram for [%s in %s] missing (run r.support)"),
                  name ? name : "", owner.c_str());
        return 0;
    }

    FILE *file = gis_open_mapset_file(element.c_str(), leaf, owner.c_str());
    if (!file)
    {
        G_warning(_("Can't read histogram for [%s in %s]"), name, owner.c_str());
        return -1;
    }

    bool valid = true;
    char line[200];
    while (fgets(line, sizeof line, file))
    {
        CELL cat;
        long count;
        if (sscanf(line, "%d:%ld", &cat, &count) != 2)
        {
            valid = false;
            break;
        }
        G_extend_histogram(cat, count, histogram);
    }
    const bool read_ok = !ferror(file);
    const int close_status = fclose(file);
    if (!valid || !read_ok || close_status != 0 || histogram->num == 0)
    {
        G_free_histogram(histogram);
        G_warning(_("Invalid histogram file for [%s in %s]"), name, owner.c_str());
        return -1;
    }

    G_sort_histogram(histogram);
    return 1;
}

/*!
 * \brief Writes the histogram information
 *
 *  Writes the histogram information associated with map layer "name"
 * \param name: name of map
 * \param histogram: struct for histogram
 * \return  1  if successful,
 *              -1  on fail
 */

int G_write_histogram (
    char *name,
    struct Histogram *histogram)
{
    FILE *fd;
    int n;
    HistogramList *list;

    fd = fopen_histogram_new (name);
    if (fd == NULL)
	return -1;

    list = histogram->list;
    for (n = 0; n < histogram->num; n++)
    {
	if (list[n].count)
	    fprintf (fd, "%ld:%ld\n", (long)list[n].cat, list[n].count);
    }
    const bool written = !ferror(fd);
    const int close_status = fclose(fd);
    return written && close_status == 0 ? 1 : -1;
}

/*!
 * \brief Writes the histogram information to file
 *
 * \param name: name of map
 * \param statf
 * \return
 */

int G_write_histogram_cs (
    char *name,
    struct Cell_stats *statf)
{
    FILE *fd;
    CELL cat;
    long count;

    fd = fopen_histogram_new (name);
    if (fd == NULL)
	return -1;
    G_rewind_cell_stats (statf);
    while (G_next_cell_stat (&cat, &count, statf))
    {
	if (count > 0)
	    fprintf (fd, "%ld:%ld\n", (long)cat, count);
    }
    const bool written = !ferror(fd);
    const int close_status = fclose(fd);
    return written && close_status == 0 ? 1 : -1;
}

/*!
 * \brief
 *
 * \param
 * \return
 */
int G_make_histogram_cs (
    struct Cell_stats *statf,
    struct Histogram *histogram)
{
    CELL cat;
    long count;

    G_init_histogram (histogram);
    G_rewind_cell_stats (statf);
    while (G_next_cell_stat (&cat, &count, statf))
	G_add_histogram (cat, count, histogram);
    G_sort_histogram (histogram);

    return 0;
}

/*!
 * \brief Sorts the histogram in ascending order by counts then category
 *
 *  Sorts the histogram in ascending order by counts then category.
 *  No combining is done.
 * \param histogram: struct for histogram
 * \return  1  if successful,
 *              -1  on fail
 */
int G_get_histogram_num (struct Histogram *histogram)
{
    return histogram->num;
}

/*!
 * \brief Returns cat for the nth element in the histogram
 *
 *  Returns cat for the nth element in the histogram
 * \param histogram: struct for histogram
 * \return CELL
 */
CELL G_get_histogram_cat (int n, struct Histogram *histogram)
{
    if (n < 0 || n >= histogram->num)
	return 0;
    return histogram->list[n].cat;
}

/*!
 * \brief Returns count for the nth element in the histogram
 *
 *  Returns count for the nth element in the histogram
 * \param n: nth element
 * \param histogram: struct for histogram
 * \return count
 */
long G_get_histogram_count (int n, struct Histogram *histogram)
{
    if (n < 0 || n >= histogram->num)
	return 0;
    return histogram->list[n].count;
}

/*!
 * \brief frees the memory allocated for the histogram
 *
 * frees the memory allocated for the histogram
 * \param histogram: struct for histogram
 * \return
 */
int G_free_histogram ( struct Histogram *histogram)
{
    if (histogram->num > 0)
	G_free(histogram->list);
    histogram->num = 0;
    histogram->list = NULL;
    return 1;
}

/*!
 * \brief Sorts the histogram
 *
 *  Sorts the histogram in ascending order by category,
 *  combining (by adding) elements that have the same category.
 * \param histogram: struct for histogram
 * \return  0  if successful,
 *              1  on fail
 */
int G_sort_histogram ( struct Histogram *histogram)
{
    int a,b,n;
    HistogramList *list;

/* if histogram only has 1 entry, nothing to do */
    if ((n = histogram->num) <= 1) return 1;

    list=histogram->list;

/* quick check to see if sorting needed */
    for (a = 1; a < n; a++)
	if (list[a-1].cat >= list[a].cat)
	    break;
    if (a >= n) return 1;

/* sort */
    qsort (list, n, sizeof(HistogramList), &cmp);

/* sum duplicate entries */
    for (a = 0, b = 1; b < n; b++)
	if (list[a].cat != list[b].cat)
	{
	    a++;
	    list[a].count = list[b].count;
	    list[a].cat   = list[b].cat;
	}
	else
	{
	    list[a].count += list[b].count;
	}
    histogram->num = a + 1;

    return 0;
}

static int cmp(const void *aa, const void *bb)
{
    const HistogramList *a = static_cast<const HistogramList *>(aa);
    const HistogramList *b = static_cast<const HistogramList *>(bb);
    if (a->cat < b->cat)
	return -1;
    if (a->cat > b->cat)
	return 1;
    return 0;
}

/*!
 * \brief Sorts the histogram by counts
 *
 *  Sorts the histogram in ascending order by counts then category.
 *  No combining is done.
 * \param histogram: struct for histogram
 * \return  0  if successful,
 *              1  on fail
 */
int G_sort_histogram_by_count ( struct Histogram *histogram)
{
    int n;
    HistogramList *list;

/* if histogram only has 1 entry, nothing to do */
    if ((n = histogram->num) <= 1) return 1;

    list=histogram->list;

/* sort */
    qsort (list, n, sizeof(HistogramList), &cmp_count);

    return 0;
}

static int cmp_count(const void *aa, const void *bb)
{
    const HistogramList *a = static_cast<const HistogramList *>(aa);
    const HistogramList *b = static_cast<const HistogramList *>(bb);
    if(a->count < b->count)
	return -1;
    if(a->count > b->count)
	return 1;
    if(a->cat < b->cat)
	return -1;
    if(a->cat > b->cat)
	return 1;
    return 0;
}

static FILE *fopen_histogram_new(char *name)
{
    const char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (!filename.empty())
    {
        const std::string element = gis_raster_misc(filename.c_str());
        if (FILE *file = gis_create_mapset_file(element.c_str(), "histogram"))
            return file;
    }
    G_warning(_("can't create histogram for [%s in %s]"),
              name ? name : "", mapset);
    return nullptr;
}

/*!
 * \brief Removes the histogram
 *
 *  Removes the histogram information associated with map layer "name"
 * \param name: name of map
 * \return 0
 */

int G_remove_histogram(char *name)
{
    const char *mapset = G_mapset();
    const std::string filename = gis_raster_name(name, mapset);
    if (!filename.empty())
    {
        const std::string element = gis_raster_misc(filename.c_str());
        std::remove(gis_file_path(element.c_str(), "histogram", mapset).c_str());
    }
    return 0;
}

/*!
 * \brief adds count to the histogram value for cat
 *
 *  adds count to the histogram value for cat
 * \param cat: category
 * \param count
 * \param histogram: struct for histogram
 * \return 0  if successful,
 *              1  on fail
 */
int G_add_histogram (
    CELL cat,
    long count,
    struct Histogram *histogram)
{
    int i;

    for (i = 0 ; i < histogram->num; i++)
	if (histogram->list[i].cat == cat)
	{
	    histogram->list[i].count += count;
	    return 1;
	}

    G_extend_histogram (cat, count, histogram);

    return 0;
}

/*!
 * \brief sets the histogram value for cat to count
 *
 *  sets the histogram value for cat to count
 * \param cat: category
 * \param count
 * \param histogram: struct for histogram
 * \return 0  if successful,
 *              1  on fail
 */
int G_set_histogram (
    CELL cat,
    long count,
    struct Histogram *histogram)
{
    int i;

    for (i = 0 ; i < histogram->num; i++)
	if (histogram->list[i].cat == cat)
	{
	    histogram->list[i].count = count;
	    return 1;
	}

    G_extend_histogram (cat, count, histogram);

    return 0;
}

/*!
 * \brief
 *
 * \param cat: category
 * \param count
 * \param histogram: struct for histogram
 * \return
 */
int G_extend_histogram (
    CELL cat,
    long count,
    struct Histogram *histogram)
{
    histogram->num++;
    histogram->list =
	static_cast<HistogramList *>(G_realloc(histogram->list, histogram->num * sizeof(HistogramList)));
    histogram->list[histogram->num-1].cat = cat;
    histogram->list[histogram->num-1].count = count;

    return 0;
}

/*!
 * \brief
 *
 * \param histogram: struct for histogram
 * \return
 */
int G_zero_histogram ( struct Histogram *histogram)
{
    int i;

    for (i = 0; i < histogram->num; i++)
	histogram->list[i].count = 0;

    return 0;
}
