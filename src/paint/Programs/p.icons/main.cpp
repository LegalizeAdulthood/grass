#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>

#include "gis.h"
#include "icon.h"
#include "run_command.h"

namespace
{
struct Icon
{
    ICON data{};
    ~Icon() { release_icon(&data); }
};

struct EditFile
{
    std::unique_ptr<char, decltype(&G_free)> name{G_tempfile(), G_free};
    ~EditFile() { if (name) std::remove(name.get()); }
};

bool prompt(const char *text, char (&answer)[1024])
{
    fprintf(stdout, "%s", text);
    fflush(stdout);
    if (!fgets(answer, sizeof(answer), stdin))
        return false;
    answer[strcspn(answer, "\r\n")] = '\0';
    G_strip(answer);
    return true;
}

void preview(char *name, ICON &icon)
{
    G_clear_screen();
    fprintf(stdout, "ICON [%s]\n\n", name);
    const std::string divider(icon.ncols, '-');
    fprintf(stdout, "%s\n", divider.c_str());
    write_icon(stdout, &icon, 0);
    fprintf(stdout, "%s\n", divider.c_str());
}

void preview_icons()
{
    char name[1024], answer[1024];
    char question[] = "Select an icon to preview";
    while (char *mapset = ask_icon_old(question, name))
    {
        Icon icon;
        if (get_icon(name, mapset, &icon.data) > 0)
            preview(name, icon.data);
        if (!prompt("Hit RETURN to continue: ", answer))
            return;
    }
}

bool edit(const std::string &editor, Icon &icon, const char *path)
{
    FILE *file = fopen(path, "w");
    if (!file)
    {
        G_warning("Cannot create temporary icon file");
        return false;
    }
    const int written = write_icon(file, &icon.data, 1);
    const int closed = fclose(file);
    if (written < 0 || closed != 0 || run_command(editor, {editor, path}) != 0)
    {
        G_warning("Cannot edit the temporary icon file");
        return false;
    }

    file = fopen(path, "r");
    if (!file)
    {
        G_warning("Cannot open the edited icon file");
        return false;
    }
    Icon updated;
    const int status = read_icon(file, &updated.data);
    fclose(file);
    if (status < 0)
        return false;
    std::swap(icon.data, updated.data);
    return true;
}

void edit_icons()
{
    char name[1024], answer[1024];
    char question[] = "Enter the icon to create or modify";
    while (ask_icon_any(question, name, 0))
    {
        Icon icon;
        const bool exists = G_find_file("icons", name, G_mapset()) != nullptr;
        if (exists && get_icon(name, G_mapset(), &icon.data) < 0)
            continue;
        if (!prompt("Enter the editor executable: ", answer))
            return;
        if (!*answer)
            continue;
        const std::string editor = answer;
        EditFile file;
        if (!file.name)
            G_fatal_error("Cannot reserve temporary icon file");

        while (edit(editor, icon, file.name.get()))
        {
            preview(name, icon.data);
            fprintf(stdout, "1. Save icon\n2. Edit again\n3. Cancel\n");
            do
            {
                if (!prompt("> ", answer))
                    return;
            }
            while (answer[1] || answer[0] < '1' || answer[0] > '3');

            if (answer[0] == '1' && put_icon(name, &icon.data) > 0)
                fprintf(stdout, "ICON %s %s\n", name, exists ? "updated" : "created");
            if (answer[0] != '2')
                break;
        }
    }
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char answer[1024]{};
    while (true)
    {
        G_clear_screen();
        fprintf(stdout, "ICONS    display/paint icon generator\n\n"
                        "1. Preview an existing icon\n2. Create or edit an icon\n\n"
                        "RETURN exits\n");
        if (!prompt("> ", answer) || !*answer)
            return EXIT_SUCCESS;
        if (answer[1])
            continue;
        if (answer[0] == '1')
            preview_icons();
        else if (answer[0] == '2')
            edit_icons();
    }
}
