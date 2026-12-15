/**************************************************************
 * G_put_cell_title (name, title)
 *   char *name        name of map file
 *   char *title       new title
 *
 *   changes the title for the cell file 'name' in  current mapset
 *
 *   returns  1 if ok, -1 if error
 *************************************************************/

#include <cstring>
#include <filesystem>
#include <string>
#include "gis.h"
#include <gis/gis_paths.h>
#include "glocale.h"

int G_put_cell_title (char *name, char *title)
{
    char *mapset;
    FILE *in, *out;
    char *tempfile;
    char cats[] = "cats";
    int line ;
    char buf[1024];

    mapset = G_mapset() ;
    in = out = 0 ;
    in = G_fopen_old (cats, name, mapset);
    if (!in)
    {
	G_warning(_("category information for [%s] in [%s] missing or invalid"), name, mapset);
	return -1;
    }

    tempfile = G_tempfile();
    out = fopen (tempfile, "w");
    if (!out)
    {
	fclose (in);
        G_warning(_("G_put_title - can't create a temp file"));
        G_free(tempfile);
	return -1;
    }

    std::string trimmed_title(title);
    G_strip(trimmed_title.data());
    for (line = 0; G_getl(buf, sizeof(buf), in); line++)
        fprintf(out, "%s\n", line == 1 ? trimmed_title.c_str() : buf);
    const bool read_ok = !ferror(in);
    fclose(in);
    const bool write_ok = fclose(out) == 0;

/* must be #cats line, title line, and label for cat 0 */
    std::error_code error;
    if (line < 3 || !read_ok || !write_ok)
        G_warning(_("category information for [%s] in [%s] invalid"), name, mapset);
    else
    {
        const std::string path = gis_file_path(cats, name, mapset);
        std::filesystem::rename(tempfile, path, error);
        if (!error)
        {
            G_free(tempfile);
            return 1;
        }
        G_warning(_("can't write category information for [%s] in [%s]"), name, mapset);
    }

    remove(tempfile);
    G_free(tempfile);
    return -1;
}
