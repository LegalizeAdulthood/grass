#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>

#include "gis.h"
#define MAIN
#include "config.h"

namespace
{
char element[] = "paint/labels";

struct LabelDraft
{
    std::unique_ptr<char, decltype(&G_free)> name{G_tempfile(), G_free};
    ~LabelDraft() { if (name) std::remove(name.get()); }
};
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_clear_screen();
    fprintf(stdout, "PAINT LABELS\n");

    char name[1024], prompt[] = "Enter new or existing labels file";
    char *mapset = G_ask_any(prompt, name, element, "labels", 0);
    if (!mapset)
        return EXIT_SUCCESS;
    if (G_legal_filename(name) < 0)
        G_fatal_error("Invalid label file name");

    LabelDraft draft;
    FILE *out = draft.name ? fopen(draft.name.get(), "w") : nullptr;
    if (!out)
        G_fatal_error("Cannot create the temporary label file");
    FILE *in = G_fopen_old(element, name, mapset);

    strcpy(config.ref, "center");
    strcpy(config.color, "black");
    strcpy(config.width, "1");
    strcpy(config.hcolor, "none");
    strcpy(config.hwidth, "0");
    strcpy(config.background, "white");
    strcpy(config.border, "black");
    strcpy(config.size, "500");
    strcpy(config.opaque, "yes");
    strcpy(config.font, "standard");

    const bool save = process_old(in, out, name) && process_new(out, name);
    const bool failed = ferror(out) != 0;
    const int closed = fclose(out);
    if (in)
        fclose(in);
    if (failed || closed != 0)
    {
        G_warning("Cannot write the temporary label file");
        return EXIT_FAILURE;
    }
    if (!save)
        return EXIT_SUCCESS;

    namespace fs = std::filesystem;
    const fs::path directory = fs::path(G_location_path()) / G_mapset() / element;
    std::error_code error;
    if (config.count == 0)
        fs::remove(directory / name, error);
    else
    {
        fs::create_directories(directory, error);
        if (!error)
            fs::rename(draft.name.get(), directory / name, error);
    }
    if (error)
    {
        G_warning("Cannot save label file [%s]: %s", name, error.message().c_str());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
