#include "dbmi.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>

static char dbmscap_files[][32] = {
    "/etc/dbmscap",
    "/lib/dbmscap",
    "/usr/lib/dbmscap",
    "/usr/local/lib/dbmscap",
    "/usr/local/dbmi/lib/dbmscap"
};

static char *dbmscap_filename(bool report_error)
{
    if (char *file = std::getenv("DBMSCAP"))
        return file;

    for (char (&file)[32] : dbmscap_files)
    {
        std::error_code error;
        if (std::filesystem::exists(file, error))
            return file;
    }
    if (report_error)
        db_error("DBMSCAP not set");
    return nullptr;
}

char *db_dbmscap_filename(void)
{
    return dbmscap_filename(true);
}

int db_has_dbms(void)
{
    return dbmscap_filename(false) != nullptr;
}

void db_copy_dbmscap_entry(dbDbmscap *dst, dbDbmscap *src)
{
    std::strcpy(dst->driverName, src->driverName);
    std::strcpy(dst->comment, src->comment);
    std::strcpy(dst->startup, src->startup);
}

/* The legacy dbmscap format is retained below for reference. */
dbDbmscap *db_read_dbmscap(void)
{
    /*
    FILE *fd;
    char *file;
    char name[1024];
    char startup[1024];
    char comment[1024];
    int line;
    */

/* START OF OLD CODE FOR dbmscap FILE - NOT USED, BUT KEEP IT FOR FUTURE */
    /* get the full name of the dbmscap file */
    /*
    file = db_dbmscap_filename();
    if (file == NULL)
	return (dbDbmscap *) NULL;
    */

    /* open the dbmscap file */
    /*
    fd = fopen (file, "r");
    if (fd == NULL)
    {
	db_syserror (file);
	return (dbDbmscap *) NULL;
    }
    */

    /* find all valid entries
     * blank lines and lines with # as first non blank char are ignored
     * format is:
     *   driver name:startup command:comment
     */
    /*
    for (line = 1; fgets (buf, sizeof buf, fd); line++)
    {
	if (sscanf (buf, "%1s", comment) != 1 || *comment == '#')
	    continue;
	if (sscanf (buf, "%[^:]:%[^:]:%[^:\n]", name, startup, comment) == 3)
	    add_entry (&list, name, startup, comment);
	else if (sscanf (buf, "%[^:]:%[^:\n]", name, startup) == 2)
	    add_entry (&list, name, startup, "");
	else
	{
	    fprintf (stderr, "%s: line %d: invalid entry\n", file, line);
	    fprintf (stderr,"%d:%s\n", line, buf);
	}
	if (list == NULL)
	    break;
    }
    fclose (fd);
    */
/* END OF OLD CODE FOR dbmscap FILE */

/* Search the installed GISBASE driver directory for database drivers. */

    const std::filesystem::path directory = std::filesystem::path(G_gisbase()) /
                                            "driver" / "db";
    std::string path = directory.string();
    int count;
    dbDirent *entries = db_dirent(path.data(), &count);
    if (!entries)
        return nullptr;

    const std::string suffix = GRASS_EXECUTABLE_SUFFIX;
    dbDbmscap *list = nullptr;
    dbDbmscap **tail = &list;

    /* Copy each driver to the end of the discovery list. */
    for (int index = 0; index < count; ++index)
    {
        dbDirent &entry = entries[index];
        const std::string filename = db_get_string(&entry.name);
        if (entry.isdir || filename.empty() || filename.front() == '.' ||
            !(entry.perm & DB_PERM_X))
            continue;
        const std::filesystem::path executable(filename);
        std::string name = filename;
        if (!suffix.empty())
        {
            if (!db_nocase_compare(executable.extension().string().c_str(), suffix.c_str()))
                continue;
            name = executable.stem().string();
        }
        const std::string startup = (directory / executable).string();
        if (name.size() >= sizeof(dbDbmscap::driverName) ||
            startup.size() >= sizeof(dbDbmscap::startup))
            continue;

        dbDbmscap *driver = static_cast<dbDbmscap *>(db_calloc(1, sizeof(dbDbmscap)));
        if (!driver)
        {
            db_free_dbmscap(list);
            db_free_dirent_array(entries, count);
            return nullptr;
        }
        std::strcpy(driver->driverName, name.c_str());
        std::strcpy(driver->startup, startup.c_str());
        *tail = driver;
        tail = &driver->next;
    }

    db_free_dirent_array(entries, count);
    return list;
}

void db_free_dbmscap(dbDbmscap *list)
{
    while (list)
    {
        dbDbmscap *next = list->next;
        std::free(list);
        list = next;
    }
}
