/************************************************************************
 * usage: i.find location mapset element file [element2 file2]...
 *
 * produces a file containing the names of files of type
 * element (cell, dig, etc) in the search path for the mapset in location
 *
 * the output file is in the format used by i.ask, which does a popup menu
 * of the files, and lets the user select one using the mouse
 *
 * at present this routine requires that both the current location/mapset
 * and the specified location/mapset be valid for the user.
 * I hope to remove this requirement some time.
 *
 * note: the list is created in other file, and when complete it is moved
 *       to the one specified on the command line. This allows programs
 *       to run this command in background and check for completion by
 *       looking for the file.
 *
 *       if there are no files, the list file is not created
 *
 ***********************************************************************/

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
#include "gis.h"
#include "local_proto.h"

namespace fs = std::filesystem;

int
main (int argc, char *argv[])
{
    FILE *fd;
    int n;
    int ok;

    if (argc < 5 || argc%2 == 0)
    {
	fprintf (stderr, "usage: %s location mapset element file\n", argv[0]);
	exit(1);
    }
    G_gisinit (argv[0]);

/*
 * this code assumes that the SEARCH PATH is not read
 * until we call G_mapset_name() in find()
 */

    G_setenv_in_memory ("LOCATION_NAME", argv[1]);
    G_setenv_in_memory ("MAPSET", argv[2]);

    for (n = 3; n < argc; n += 2)
    {
/* get this list into a temp file first */
        const fs::path output = argv[n + 1];
        char *suffix = G_tempfile();
        const fs::path temporary = output.parent_path() /
            (".grass-" + fs::path(suffix).filename().string());
        G_free(suffix);
        fd = fopen(temporary.string().c_str(), "wb");
	if (fd == NULL)
	{
	    perror(temporary.string().c_str());
	    exit(1);
	}
        ok = find(fd, argv[n]);
        if (fclose(fd) != 0)
            ok = -1;

/* move the temp file to the real file
 * this allows programs to run i.find in the background
 * and check for completion by looking for the file
 */
        std::error_code error;
        if (ok >= 0)
            fs::remove(output, error);
        if (ok > 0 && !error)
            fs::rename(temporary, output, error);
        if (ok <= 0 || error) {
            std::error_code cleanup;
            fs::remove(temporary, cleanup);
        }
        if (ok < 0 || error)
            G_fatal_error("Unable to write imagery file list <%s>", argv[n + 1]);
    }

    return 0;
}

int find(FILE *fd, char *element)
{
    int name_width = 0;
    int mapset_width = 0;
    if (fwrite(&name_width, sizeof(name_width), 1, fd) != 1 ||
        fwrite(&mapset_width, sizeof(mapset_width), 1, fd) != 1)
        return -1;

    for (int index = 0; char *mapset = G_mapset_name(index); ++index) {
        char directory[4096];
        char empty[] = "";
        G_file_name(directory, element, empty, mapset);
        std::error_code error;
        fs::directory_iterator entry(directory, error);
        std::vector<std::string> names;
        for (const fs::directory_iterator end; !error && entry != end; entry.increment(error)) {
            const std::string name = entry->path().filename().string();
            if (!name.empty() && name.front() != '.')
                names.push_back(name);
        }
        if (error || names.empty())
            continue;

        std::sort(names.begin(), names.end());
        mapset_width = std::max(mapset_width, static_cast<int>(std::string(mapset).size()));
        for (const std::string &name : names) {
            name_width = std::max(name_width, static_cast<int>(name.size()));
            if (fprintf(fd, "%s %s\n", name.c_str(), mapset) < 0)
                return -1;
        }
    }
    if (name_width == 0)
        return 0;
    if (fseek(fd, 0, SEEK_SET) != 0 ||
        fwrite(&name_width, sizeof(name_width), 1, fd) != 1 ||
        fwrite(&mapset_width, sizeof(mapset_width), 1, fd) != 1)
        return -1;
    return 1;
}
