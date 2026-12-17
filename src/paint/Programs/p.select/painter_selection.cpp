#include <algorithm>
#include <filesystem>

#include "gis.h"
#include "painter_selection.h"

namespace
{
namespace fs = std::filesystem;

fs::path painter_directory()
{
    return fs::path(G_gisbase()) / "etc/paint/driver.sh";
}

bool found_painter(char *name)
{
    std::error_code error;
    return G_legal_filename(name) >= 0 &&
           fs::is_regular_file(painter_directory() / name, error);
}
}

std::vector<std::string> list_painters()
{
    std::vector<std::string> names;
    std::error_code error;
    fs::directory_iterator current(painter_directory(), error), end;
    for (; current != end; current.increment(error))
    {
        if (error)
            break;
        if (current->is_regular_file(error))
        {
            std::string name = current->path().filename().string();
            if (G_legal_filename(name.data()) >= 0)
                names.push_back(name);
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}

int select_painter(char *name, bool quiet)
{
    if (!found_painter(name))
    {
        G_unsetenv("PAINTER");
        fprintf(stderr, "Painter [%s] was not found\n", name);
        return 1;
    }
    G_setenv("PAINTER", name);
    if (!quiet)
        fprintf(stdout, "PAINTER %s selected\n", name);
    return 0;
}

bool show_current_painter()
{
    char *name = G_getenv_optional("PAINTER");
    if (!name)
        return false;
    if (!found_painter(name))
    {
        G_unsetenv("PAINTER");
        return false;
    }
    fprintf(stdout, "%s\n", name);
    return true;
}
