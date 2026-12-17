#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "gis.h"
#include "site_file.h"

namespace
{
bool starts_site(const std::string &record)
{
    if (record.empty())
        return false;
    const unsigned char first = static_cast<unsigned char>(record.front());
    return std::isdigit(first) || first == '-' || first == '+';
}

void convert_record(std::string &record)
{
    if (!starts_site(record))
        return;

    // Change old numeric attribute markers while keeping quoted text intact.
    bool quoted = false;
    for (std::size_t offset = 0; offset < record.size(); ++offset)
    {
        char &value = record[offset];
        if (quoted && value == '\\' && offset + 1 < record.size())
            ++offset;
        else if (value == '"')
            quoted = !quoted;
        else if (!quoted && value == '#')
            value = '%';
    }
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Update legacy spline input attributes in a sites list.";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Name of a sites list in the current mapset";
    input->gisprompt = "old,site_lists,sites,input";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        if (!G_find_file2("site_lists", input->answer, G_mapset()))
            throw std::runtime_error("Sites list not found in the current mapset");

        SiteFile converted(input->answer);
        const std::filesystem::path path = std::filesystem::path(G_location_path()) /
            G_mapset() / "site_lists" / converted.name();
        std::ifstream source(path);
        if (!source)
            throw std::runtime_error("Cannot open legacy sites list");

        std::string record;
        while (std::getline(source, record))
        {
            convert_record(record);
            const char *ending = source.eof() ? "" : "\n";
            if (fprintf(converted.stream(), "%s%s", record.c_str(), ending) < 0)
                throw std::runtime_error("Cannot write converted sites list");
        }
        if (source.bad())
            throw std::runtime_error("Cannot read legacy sites list");

        // Close the input before replacing it so the rewrite also works on Windows.
        source.close();
        converted.publish();
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
