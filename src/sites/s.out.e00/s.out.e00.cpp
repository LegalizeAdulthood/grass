#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "gis.h"
#include "site.h"

/******************************************************************/
/*                                                                */
/* s.out.e00 -- export sites to an ESRI e00 archive               */
/*  - M. Wurtz (v1.1) jan 2000                                    */
/*                                                                */
/* This program is an attempt to write a .e00 file                */
/* Since e00 is NOT a public format, this program                 */
/* is mainly based on analysis of existing files.                 */
/*                                                                */
/* There is then no warranty about this program and you are       */
/* warned that it will run at your own risks.                     */
/*                                                                */
/******************************************************************/

namespace
{
struct Label
{
    double east;
    double north;
    long category;
};

std::vector<Label> read_labels(char *name)
{
    char *mapset = G_find_file2("site_lists", name, "");
    if (!mapset)
        throw std::runtime_error(std::string("Sites list not found: ") + name);

    std::unique_ptr<FILE, decltype(&fclose)> stream(G_sites_open_old(name, mapset),
                                                  fclose);
    if (!stream)
        throw std::runtime_error("Cannot open sites list");

    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(stream.get(), &dimensions, &category, &strings, &numbers))
        throw std::runtime_error("Cannot identify the sites list format");

    std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Cannot allocate a sites record");

    std::vector<Label> labels;
    int result = 0;
    while ((result = G_site_get(stream.get(), site.get())) == 0)
    {
        if (labels.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::runtime_error("Too many sites for an E00 coverage");
        const long record = static_cast<long>(labels.size()) + 1;
        labels.push_back({site->east, site->north,
                          category == CELL_TYPE ? site->ccat : record});
    }
    if (result != EOF || ferror(stream.get()))
        throw std::runtime_error("Cannot read a sites record");
    return labels;
}

std::string coverage_name(const char *name)
{
    std::string result;
    for (const unsigned char *letter = reinterpret_cast<const unsigned char *>(name);
         *letter && result.size() < 27; ++letter)
    {
        if (std::isalnum(*letter))
            result.push_back(static_cast<char>(std::toupper(*letter)));
        else if (result.empty())
            result.push_back('X');
        else
            break;
    }
    return result;
}

void write_labels(FILE *output, const std::vector<Label> &labels)
{
    // LAB SECTION
    fprintf(output, "LAB  3\n");
    int index = 0;
    for (const Label &label : labels)
    {
        fprintf(output, "%10d%10d%21.14E%21.14E\n", ++index, 0, label.east, label.north);
        fprintf(output, "%21.14E%21.14E\n", label.east, label.north);
        fprintf(output, "%21.14E%21.14E\n", label.east, label.north);
    }
    fprintf(output, "%10d%10d%21.14E%21.14E\n", -1, 0, 0.0, 0.0);
}

void write_info(FILE *output, const std::string &name,
                const std::vector<Label> &labels)
{
    Cell_head bounds{};
    if (labels.empty())
        G_get_window(&bounds);
    else
    {
        bounds.west = bounds.east = labels.front().east;
        bounds.south = bounds.north = labels.front().north;
        for (const Label &label : labels)
        {
            bounds.west = std::min(bounds.west, label.east);
            bounds.east = std::max(bounds.east, label.east);
            bounds.south = std::min(bounds.south, label.north);
            bounds.north = std::max(bounds.north, label.north);
        }
    }

    // INFO SECTION
    fprintf(output, "IFO  2\n%-32.32sXX   4   4  16         1\n", (name + ".BND").c_str());
    fprintf(output, "%s\n%s\n%s\n%s\n",
        "XMIN              4-1   14-1  12 3 60-1  -1  -1-1                   1-",
        "YMIN              4-1   54-1  12 3 60-1  -1  -1-1                   2-",
        "XMAX              4-1   94-1  12 3 60-1  -1  -1-1                   3-",
        "YMAX              4-1  134-1  12 3 60-1  -1  -1-1                   4-");
    fprintf(output, "%14.7E%14.7E%14.7E%14.7E\n",
            bounds.west, bounds.south, bounds.east, bounds.north);

    const std::string base = name.substr(0, 13);
    fprintf(output, "%-32.32sXX   4   4  16%10ld\n", (name + ".PAT").c_str(),
            static_cast<long>(labels.size()));
    fprintf(output, "%-16.16s%s\n%-16.16s%s\n%-16.16s%s\n%-16.16s%s\n",
        "AREA", "  4-1   14-1  12 3 60-1  -1  -1-1                   1-",
        "PERIMETER", "  4-1   54-1  12 3 60-1  -1  -1-1                   2-",
        (base + "#").c_str(), "  4-1   94-1   5-1 50-1  -1  -1-1                   3-",
        (base + "-ID").c_str(), "  4-1  134-1   5-1 50-1  -1  -1-1                   4-");

    long index = 0;
    for (const Label &label : labels)
        fprintf(output, "%14.7E%14.7E%11ld%11ld\n", 0.0, 0.0, ++index, label.category);

    fprintf(output, "EOI\nEOS\n");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Write an Arc-Info point coverage in E00 format.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Name of the sites list to export";

    Option *filename = G_define_option();
    filename->key = "output";
    filename->type = TYPE_STRING;
    filename->description = "Output E00 file (default: standard output)";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        const std::vector<Label> labels = read_labels(input->answer);
        std::unique_ptr<FILE, decltype(&fclose)> file(nullptr, fclose);
        if (filename->answer)
        {
            file.reset(fopen(filename->answer, "w"));
            if (!file)
                throw std::runtime_error(std::string("Cannot open E00 output: ") + filename->answer);
        }
        FILE *output = file ? file.get() : stdout;
        fprintf(output, "EXP  0 %s/site_lists/%s\n", G_location_path(), input->answer);
        write_labels(output, labels);
        // Tolerance, spatial index, log, and projection sections are omitted.
        write_info(output, coverage_name(input->answer), labels);
        if (fflush(output) == EOF || ferror(output))
            throw std::runtime_error("Cannot write E00 output");
        if (file && fclose(file.release()) == EOF)
            throw std::runtime_error("Cannot close E00 output");
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
