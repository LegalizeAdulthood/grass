#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"
#include <gis/raster_metadata.h>

static constexpr char null_string[] = "null";
static int reclass_type(FILE *file, char *name, char *mapset);
static int get_reclass_table(FILE *file, struct Reclass *reclass);

/*!
 * \brief reclass file?
 *
 * This function determines if the raster file
 * <b>name</b> in <b>mapset</b> is a reclass file.
 * If it is, then the name and mapset of the referenced
 * raster file are copied into the <b>r_name</b> and <b>r_mapset</b>
 * buffers.
 * Returns 1 if <b>name</b> is a reclass file, 0 if it is not, and -1 if
 * there was a problem reading the raster header for <b>name.</b>
 *
 *  \param name
 *  \param mapset
 *  \param r_name
 *  \param r_mapset
 *  \return int
 */

int G_is_reclass (char *name, char *mapset, char *rname, char *rmapset)
{
    FILE *fd;
    int type;

    fd = gis_open_cell_header(name, mapset);
    if (fd == NULL)
	return -1;

    type = reclass_type (fd, rname, rmapset);
    fclose (fd);
    if (type < 0)
	return -1;
    else
	return type != 0;
}


/*!
 * \brief get child reclass maps list
 *
 * This function generates a
 * child reclass maps list from the cell_misc/reclassed_to file which stores
 * this list. The cell_misc/reclassed_to file is written by
 * G_put_reclass().
 * G_is_reclassed_to() is used by g.rename, g.remove and r.reclass to
 * prevent accidentally deleting the parent map of a reclassed raster map.
 *
 *  \param name
 *  \param mapset
 *  \param nrmaps
 *  \param rmaps
 *  \return int
 */

int G_is_reclassed_to(char *name, char *mapset, int *nrmaps, char ***rmaps)
{
    const std::string filename = gis_raster_name(name, mapset);
    if (filename.empty())
        return -1;

    const std::string element = gis_raster_misc(filename.c_str());
    FILE *file = gis_open_mapset_file(element.c_str(), "reclassed_to", mapset);
    if (!file)
        return -1;

    std::vector<std::string> maps;
    char line[256];
    while (fgets(line, sizeof line, file))
    {
        const char *begin = line + std::strspn(line, " \t");
        const std::size_t len = std::strcspn(begin, "# \t\r\n");
        if (len)
            maps.emplace_back(begin, len);
    }
    const bool read_ok = !ferror(file);
    const int closed = fclose(file);
    if (!read_ok || closed != 0 ||
        maps.size() >= std::numeric_limits<int>::max() / sizeof(char *))
        return -1;

    const int count = static_cast<int>(maps.size());
    if (nrmaps)
        *nrmaps = count;
    if (rmaps)
    {
        *rmaps = nullptr;
        if (count > 0)
        {
            *rmaps = static_cast<char **>(G_calloc(count + 1, sizeof(char *)));
            for (int i = 0; i < count; ++i)
                (*rmaps)[i] = G_store(maps[i].c_str());
            // The legacy result includes the list terminator when returned.
            return count + 1;
        }
    }
    return count;
}

int G_get_reclass (char *name, char *mapset, struct Reclass *reclass)
{
    FILE *fd;
    int stat;

    fd = gis_open_cell_header(name, mapset);
    if (fd == NULL)
	return -1;
    *reclass = {};
    reclass->type = reclass_type (fd, reclass->name, reclass->mapset);
    if (reclass->type <= 0)
    {
	fclose (fd);
	return reclass->type;
    }

    switch (reclass->type)
    {
    case RECLASS_TABLE:
	stat = get_reclass_table (fd, reclass);
	break;
    default:
	stat = -1;
    }

    const int closed = fclose(fd);
    if (stat == -2)
        G_warning(_("Too many reclass categories for [%s in %s]"),
                  name, mapset ? mapset : "");
    else if (stat < 0 || closed != 0)
        G_warning(_("Illegal reclass format in header file for [%s in %s]"),
                  name, mapset ? mapset : "");

    if (stat < 0 || closed != 0)
    {
        G_free_reclass(reclass);
        return -1;
    }
    return stat;
}

int G_free_reclass (struct Reclass *reclass)
{
    switch (reclass->type)
    {
    case RECLASS_TABLE:
	if (reclass->num > 0)
	    G_free (reclass->table);
        reclass->num = 0;
        reclass->table = nullptr;
	break;
    default:
	break;
    }

    return 0;
}

static int reclass_type( FILE *fd,char *rname,char *rmapset)
{
    char buf[128];
    char label[128], arg[128];
    int i;
    int type;

/* Check to see if this is a reclass file */
    if (fgets(buf,sizeof(buf),fd) == NULL)
	return 0;
    if (strncmp(buf,"reclas",6))
	return 0;
/* later may add other types of reclass */
    type = RECLASS_TABLE;

/* Read the mapset and file name of the REAL cell file */
    *rname = *rmapset = 0;
    for (i=0; i<2; i++)
    {
	if (fgets(buf,sizeof buf,fd) == NULL)
	    return -1;
	if(sscanf(buf,"%[^:]:%s", label, arg) != 2)
	    return -1;
        if (std::strlen(arg) >= sizeof(Reclass::name))
            return -1;
	if (! strncmp(label, "maps", 4))
	    strcpy(rmapset, arg) ;
	else if (! strncmp(label, "name", 4))
	    strcpy(rname, arg) ;
	else
	    return -1;
    }
    if (*rmapset && *rname)
	return type;
    else
	return -1;
}

std::FILE *gis_open_cell_header(const char *name, const char *mapset)
{
    const char *qualifier = gis_mapset_separator(name);
    const char *owner = mapset && *mapset ? mapset : qualifier ? qualifier + 1 : nullptr;
    std::string filename = gis_raster_name(name, owner);
    if (filename.empty())
        return nullptr;
    if (!owner)
    {
        char element[] = "cellhd";
        owner = G_find_file2(element, filename.data(), nullptr);
        if (!owner)
            return nullptr;
    }
    return gis_open_mapset_file("cellhd", filename.c_str(), owner);
}

int G_put_reclass (char *name, struct Reclass *reclass)
{
    FILE *fd;
    long min, max;
    const char *current = G_mapset();
    const std::string filename = gis_raster_name(name, current);
    if (filename.empty())
        return -1;

    switch (reclass->type)
    {
    case RECLASS_TABLE:
	if (reclass->min > reclass->max || reclass->num <= 0)
	{
	    G_fatal_error (_("Illegal reclass request"));
	    return -1;
	}
	break;
    default:
	G_fatal_error (_("Illegal reclass type"));
	return -1;
    }

    fd = gis_create_mapset_file("cellhd", filename.c_str());
    if (fd == NULL)
    {
	G_warning (_("Unable to create header file for [%s in %s]"),
		name, G_mapset());
	return -1;
    }

    fprintf (fd, "reclass\n");
    fprintf (fd, "name: %s\n", reclass->name);
    fprintf (fd, "mapset: %s\n", reclass->mapset);

/* find first non-null entry */
    for (min = 0; min < reclass->num; min++)
	if (!G_is_c_null_value(&reclass->table[min]))
	    break;
/* find last non-zero entry */
    for (max = reclass->num-1; max >= 0; max--)
	if (!G_is_c_null_value(&reclass->table[max]))
	    break;

/*
 * if the resultant table is empty, write out a dummy table
 * else write out the table
 *   first entry is #min
 *   rest are translations for cat min+i
 */
    if (min > max)
	fprintf (fd, "0\n");
    else
    {
	fprintf(fd, "#%lld\n", static_cast<long long>(reclass->min) + min);
	while (min <= max)
	{
	    if (G_is_c_null_value(&reclass->table[min]))
	       fprintf (fd, "%s\n", null_string);
            else
	       fprintf (fd, "%ld\n", (long) reclass->table[min]);
	    min++;
        }
    }
    const bool written = !ferror(fd);
    const int closed = fclose(fd);
    if (!written || closed != 0)
        return -1;

    const std::string parent = gis_raster_name(reclass->name, reclass->mapset);
    if (parent.empty() || G_legal_filename(reclass->mapset) == -1)
        return 1;
    const std::string element = gis_raster_misc(parent.c_str());
    fd = gis_open_mapset_file(element.c_str(), "reclassed_to", reclass->mapset, "a+");
    if (!fd)
    {
#if 0
        G_warning(_("Unable to create dependency file in [%s in %s]"),
                  parent.c_str(), reclass->mapset);
#endif
        return 1;
    }

    rewind(fd);
    const std::string child = filename + "@" + current;
    char line[256];
    while (fgets(line, sizeof line, fd))
    {
        line[std::strcspn(line, "\r\n")] = 0;
        if (child == line)
            break;
    }
    if (feof(fd))
        fprintf(fd, "%s\n", child.c_str());
    fclose(fd);
    return 1;
}

static int get_reclass_table(FILE *fd, struct Reclass *reclass)
{
    char line[128];
    CELL minimum = 0;
    bool first = true;
    std::vector<CELL> categories;

    /* Grow the table as entries are read. Transfer ownership only after
     * the table and its category bounds have been checked. */
    while (fgets(line, sizeof line, fd))
    {
        CELL cat;
        if (first)
        {
            first = false;
            if (sscanf(line, "#%d", &minimum) == 1)
                continue;
        }

        if (std::strncmp(line, null_string, sizeof null_string - 1) == 0)
            G_set_c_null_value(&cat, 1);
        else if (sscanf(line, "%d", &cat) != 1)
            return -1;
        if (categories.size() == std::numeric_limits<int>::max() / sizeof(CELL))
            return -2;
        categories.push_back(cat);
    }

    const std::int64_t maximum = std::int64_t{minimum} +
        static_cast<std::int64_t>(categories.size()) - 1;
    if (maximum < std::numeric_limits<CELL>::min() ||
        maximum > std::numeric_limits<CELL>::max() || ferror(fd))
        return -1;

    reclass->min = minimum;
    reclass->max = static_cast<CELL>(maximum);
    reclass->num = static_cast<int>(categories.size());
    if (reclass->num)
    {
        reclass->table = static_cast<CELL *>(G_calloc(reclass->num, sizeof(CELL)));
        std::memcpy(reclass->table, categories.data(), categories.size() * sizeof(CELL));
    }
    return 1;
}
