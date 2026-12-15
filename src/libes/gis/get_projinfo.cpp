#include <gis/projection_metadata.h>
#include <gis/gis_fd.h>
#include <cstdlib>
#include <gis/gis_paths.h>
#include  "gis.h"
#include  "glocale.h"
static struct Key_Value *read_projection_file(const char *name)
{
    std::string path = gis_file_path(nullptr, name, "PERMANENT");
    if (!gis_path_exists(path.c_str()))
    {
        fprintf(stderr, _("%s file not found for location %s\n"),
                name, G_location());
        return nullptr;
    }

    int status;
    struct Key_Value *keys = G_read_key_value_file(path.data(), &status);
    if (status != 0)
    {
        fprintf(stderr, _("ERROR in reading %s file for location %s\n"),
                name, G_location());
        return nullptr;
    }
    return keys;
}

struct Key_Value *G_get_projunits(void)
{
    return read_projection_file(UNIT_FILE);
}

struct Key_Value *G_get_projinfo(void)
{
    return read_projection_file(PROJECTION_FILE);
}

void gis_show_projection_list(const char *path)
{
    FILE *input = fopen(path, "r");
    if (!input)
        return;

#if defined(HAVE_IO_H)
    const bool terminal = _isatty(_fileno(stdout)) != 0;
#elif defined(HAVE_UNISTD_H)
    const bool terminal = isatty(fileno(stdout)) != 0;
#else
    const bool terminal = false;
#endif
    const char *pager = terminal ? getenv("GRASS_PAGER") : nullptr;
    FILE *pipe = pager && *pager ? G_popen(pager, "w") : nullptr;
    FILE *output = pipe ? pipe : stdout;
    char buffer[1024];
    while (const std::size_t count = fread(buffer, 1, sizeof(buffer), input))
        if (fwrite(buffer, 1, count, output) != count)
            break;

    fclose(input);
    if (pipe)
        G_pclose(pipe);
}
