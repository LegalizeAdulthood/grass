#include "dbmi.h"
#include "config.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#ifdef HAVE_IO_H
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

static int get_perm(const std::filesystem::path &path)
{
    int perm = 0;
#ifdef HAVE_IO_H
    /* The C runtime access flags can be used without unistd.h. */
    const std::string name = path.string();
    if (_access(name.c_str(), 4) == 0)
        perm |= DB_PERM_R;
    if (_access(name.c_str(), 2) == 0)
        perm |= DB_PERM_W;
    std::error_code error;
    if (std::filesystem::is_directory(path, error) ||
        db_nocase_compare(path.extension().string().c_str(), GRASS_EXECUTABLE_SUFFIX))
        perm |= DB_PERM_X;
#else
    if (access(path.c_str(), R_OK) == 0)
        perm |= DB_PERM_R;
    if (access(path.c_str(), W_OK) == 0)
        perm |= DB_PERM_W;
    if (access(path.c_str(), X_OK) == 0)
        perm |= DB_PERM_X;
#endif
    return perm;
}

/* Read a directory and build an array of dbDirent entries.
 * Append one entry whose name pointer marks the end of the array.
 */
dbDirent *db_dirent(char *dirname, int *n)
{
    db_clear_error();
    *n = 0;

    const std::filesystem::path directory(dirname);
    std::vector<std::filesystem::path> paths;
    std::error_code error;
    const std::filesystem::directory_iterator end;
    for (std::filesystem::directory_iterator entry(directory, error);
         !error && entry != end; entry.increment(error))
        paths.push_back(entry->path());
    if (error)
    {
        const std::string message = directory.string() + ": " + error.message();
        db_error(message.c_str());
        return nullptr;
    }

    /* Keep the dot entries reported by the legacy directory API. */
    paths.push_back(directory / ".");
    paths.push_back(directory / "..");
    std::sort(paths.begin(), paths.end(),
              [](const std::filesystem::path &first, const std::filesystem::path &second) {
                  return first.filename() < second.filename();
              });
    if (paths.size() >= INT_MAX)
    {
        db_memory_error();
        return nullptr;
    }

    const int count = static_cast<int>(paths.size());
    dbDirent *entries = db_alloc_dirent_array(count + 1);
    if (!entries)
        return nullptr;
    for (int index = 0; index < count; ++index)
    {
        const std::filesystem::path &path = paths[index];
        const std::string name = path.filename().string();
        if (db_set_string(&entries[index].name, name.c_str()) != DB_OK)
        {
            db_free_dirent_array(entries, count);
            return nullptr;
        }
        entries[index].perm = get_perm(path);
        entries[index].isdir = std::filesystem::is_directory(path, error);
    }
    entries[count].name.string = nullptr;
    *n = count;
    return entries;
}

void db_free_dirent_array(dbDirent *dirent, int count)
{
    if (dirent)
    {
        for (int index = 0; index < count; ++index)
            db_free_string(&dirent[index].name);
        std::free(dirent);
    }
}

dbDirent *db_alloc_dirent_array(int count)
{
    dbDirent *entries = static_cast<dbDirent *>(db_calloc(count, sizeof(dbDirent)));
    if (entries)
    {
        for (int index = 0; index < count; ++index)
            db_init_string(&entries[index].name);
    }
    return entries;
}
