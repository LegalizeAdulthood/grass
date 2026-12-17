#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>
#include "list.h"
#include "file_transfer.h"

namespace fs = std::filesystem;

static bool read_text(const fs::path &path, std::string &text)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        return false;
    text.assign(std::istreambuf_iterator<char>(input),
                std::istreambuf_iterator<char>());
    return !input.bad();
}

static bool stage_text(const fs::path &path, const std::string &text,
                       const fs::path &scratch, std::vector<ManageFileTransfer> &files)
{
    const std::string id = std::to_string(files.size());
    const fs::path staged = scratch / id;
    std::ofstream output(staged, std::ios::binary);
    if (!output)
        return false;
    output << text;
    output.close();
    if (!output)
        return false;
    files.push_back({staged, path, scratch / (id + ".old")});
    return true;
}

static bool stage_child_header(const char *child, char *mapset, const char *old_name,
                               const char *replacement, const fs::path &location,
                               const fs::path &scratch, std::vector<ManageFileTransfer> &files)
{
    std::string file_name(child);
    std::string owner(mapset);
    const std::size_t separator = file_name.find('@');
    if (separator != std::string::npos)
    {
        owner = file_name.substr(separator + 1);
        file_name.resize(separator);
    }
    if (G_legal_filename(file_name.data()) < 0 || G_legal_filename(owner.data()) < 0)
        return false;

    const fs::path header = location / owner / "cellhd" / file_name;
    std::error_code error;
    if (!fs::exists(header, error))
        return !error;

    char parent[256], parent_mapset[256];
    const int kind = G_is_reclass(file_name.data(), owner.data(), parent, parent_mapset);
    if (kind < 0)
        return false;
    if (kind == 0 || std::strcmp(parent, old_name) != 0 ||
        std::strcmp(parent_mapset, mapset) != 0)
        return true;

    std::string data;
    if (!read_text(header, data))
        return false;
    const std::size_t first_end = data.find('\n');
    if (first_end == std::string::npos)
        return false;
    const std::size_t end = data.find_first_of("\r\n", first_end + 1);
    if (end == std::string::npos)
        return false;
    data.replace(first_end + 1, end - first_end - 1, std::string("name: ") + replacement);
    if (!stage_text(header, data, scratch, files))
        return false;
    fprintf(stderr, " %s\n", child);
    return true;
}

static bool stage_parent_reference(char *name, char *mapset, const char *replacement,
                                   const fs::path &location, const fs::path &scratch,
                                   std::vector<ManageFileTransfer> &files)
{
    char parent[256], owner[256];
    const int kind = G_is_reclass(name, mapset, parent, owner);
    if (kind <= 0)
        return kind == 0;
    if (G_legal_filename(parent) < 0 || G_legal_filename(owner) < 0)
        return false;
    const fs::path references = location / owner / "cell_misc" / parent / "reclassed_to";
    std::error_code error;
    if (!fs::exists(references, error))
        return !error;
    std::string data;
    if (!read_text(references, data))
        return false;
    const std::string from = std::string(name) + "@" + mapset;
    const std::string to = std::string(replacement) + "@" + mapset;
    for (std::size_t line = 0; line < data.size();)
    {
        const std::size_t start = data.find_first_not_of(" \t", line);
        if (start == std::string::npos)
            break;
        const std::size_t end = data.find_first_of(" \t\r\n#", start);
        const std::size_t length = (end == std::string::npos ? data.size() : end) - start;
        if (data.compare(start, length, from) == 0)
        {
            data.replace(start, length, to);
            return stage_text(references, data, scratch, files);
        }
        line = data.find('\n', line);
        if (line == std::string::npos)
            break;
        ++line;
    }
    return true;
}

int do_rename(int index, char *name, char *replacement)
{
    fprintf(stdout, "RENAME [%s] to [%s]\n", name, replacement);
    if (std::strcmp(name, replacement) == 0)
        return 1;

    char *mapset = G_mapset();
    const fs::path location(G_internal_location_path());
    const fs::path directory = location / mapset;
    char *temporary = G_tempfile();
    const fs::path scratch(temporary);
    G_free(temporary);

    std::error_code error;
    if (!fs::create_directory(scratch, error))
    {
        G_warning("Cannot stage rename for <%s>", name);
        return -1;
    }

    std::vector<ManageFileTransfer> files;
    bool ready = true;
    const bool raster = std::strcmp(list[index].element[0], "cell") == 0;
    if (raster)
    {
        char **children = nullptr;
        const fs::path references = directory / "cell_misc" / name / "reclassed_to";
        const bool has_references = fs::exists(references, error);
        ready = !error;
        const int count = has_references ? G_is_reclassed_to(name, mapset, nullptr, &children) : 0;
        if (count < 0)
            ready = false;
        if (count > 0)
        {
            fprintf(stderr, "Renaming in reclassed map%s...\n", children[1] ? "s" : "");
            for (char **child = children; *child; ++child)
            {
                if (ready)
                    ready = stage_child_header(*child, mapset, name, replacement,
                                               location, scratch, files);
                G_free(*child);
            }
            G_free(children);
        }
        if (ready)
            ready = stage_parent_reference(name, mapset, replacement, location,
                                           scratch, files);
    }

    const int len = get_description_len(index);
    for (int i = 0; ready && i < list[index].nelem + raster; ++i)
    {
        const fs::path element = i == list[index].nelem ? fs::path("colr2") / mapset :
                                                        fs::path(list[index].element[i]);
        const fs::path source = directory / element / name;
        const bool present = fs::exists(source, error);
        if (error)
        {
            ready = false;
            break;
        }
        const std::string id = std::to_string(files.size());
        files.push_back({present ? source : fs::path(), directory / element / replacement,
                         scratch / (id + ".old")});
        if (i < list[index].nelem)
            fprintf(stdout, " %-*s %s\n", len, list[index].desc[i], present ? "" : "MISSING");
    }

    if (ready)
        return transfer_map_files(files, scratch);
    G_warning("Cannot prepare rename of <%s>", name);
    fs::remove_all(scratch, error);
    return -1;
}
