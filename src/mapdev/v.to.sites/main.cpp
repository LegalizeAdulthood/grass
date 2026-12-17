/*-
**  v.to_sites.c:  source for command line version
**
**  Written by Dave Gerdes  6/89
**
**  GRASS4.0 - converted for new parser - DKS 12/90
**  GRASS4.2 - added -d option - BB 07/98
**
**  US Army Construction Engineering Research Lab
**
**
*/

#include "vector_site_samples.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "site.h"

namespace
{
namespace fs = std::filesystem;

enum class LabelMode { category, number, text };

class SiteFile
{
public:
    explicit SiteFile(const std::string &name)
        : destination_(fs::path(G_location_path()) / G_mapset() / "site_lists" / name),
          file_(nullptr, fclose)
    {
        char element[] = "site_lists";
        G_make_mapset_element(element);
        const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
        temporary_ = temporary.get();
        file_.reset(std::fopen(temporary.get(), "w"));
        if (!file_)
            throw std::runtime_error("Unable to open the temporary site list");
    }

    ~SiteFile()
    {
        file_.reset();
        std::error_code ignored;
        if (!temporary_.empty())
            fs::remove(temporary_, ignored);
    }

    FILE *stream() const { return file_.get(); }

    void publish()
    {
        if (fclose(file_.release()) != 0)
            throw std::runtime_error("Unable to finish writing the site list");
        std::error_code error;
        fs::rename(temporary_, destination_, error);
        if (error)
            throw std::runtime_error("Unable to publish the site list: " + error.message());
        temporary_.clear();
    }

private:
    fs::path destination_;
    fs::path temporary_;
    std::unique_ptr<FILE, decltype(&fclose)> file_;
};

void write_site(FILE *output, const VectorSiteSample &sample, bool tagged,
                LabelMode mode, bool as_double, Categories *categories)
{
    Site site{};
    site.east = sample.east;
    site.north = sample.north;
    site.cattype = tagged && !as_double ? CELL_TYPE : -1;
    const CELL category = sample.category.value_or(0);
    site.ccat = category;

    double number = 0;
    std::array<char, MAX_SITE_STRING> copied_label{};
    char *text = copied_label.data();
    if (tagged && mode == LabelMode::text)
    {
        std::string_view label = sample.category ? G_get_cat(category, categories) : "";
        // A quoted blank keeps this column present in an unlabeled record.
        // The site reader stops when an expected string attribute is absent.
        if (label.empty())
            label = " ";
        // The site writer escapes quotes in the supplied buffer in place.
        const std::size_t escaped = label.size() + std::count(label.begin(), label.end(), '"');
        if (escaped + 4 >= copied_label.size())
            throw std::runtime_error("Vector category label is too long for a site list");
        std::copy(label.begin(), label.end(), copied_label.begin());
        site.str_alloc = 1;
        site.str_att = &text;
    }
    else if (tagged && (mode == LabelMode::number || as_double))
    {
        number = mode == LabelMode::number ?
                 (sample.category ? std::strtod(G_get_cat(category, categories), nullptr) : 0) :
                 category;
        site.dbl_alloc = 1;
        site.dbl_att = &number;
    }

    if (G_site_put(output, &site) != 0 || ferror(output))
        throw std::runtime_error("Unable to write a vector site sample");
}

std::size_t area_label_sites(FILE *output, const std::string &input,
                             const char *mapset, std::string &name)
{
    const fs::path path = fs::path(G_location_path()) / mapset / "dig_att" / input;
    std::ifstream labels(path);
    if (!labels)
        throw std::runtime_error("Unable to open the vector attribute file");

    Site_head header{};
    header.name = name.data();
    std::string description = "Sites generated from " + input + " label points.";
    header.desc = description.data();
    if (G_site_put_head(output, &header) != 0 || ferror(output))
        throw std::runtime_error("Unable to write the area label header");

    std::size_t count = 0;
    std::string line;
    while (std::getline(labels, line))
    {
        // Skip the header and all attributes that do not label an area.
        if (line.empty() || line.front() != 'A')
            continue;
        std::istringstream row(line);
        char type = '\0';
        CELL category = 0;
        VectorSiteSample sample{};
        if (!(row >> type >> sample.east >> sample.north >> category))
            throw std::runtime_error("Invalid vector area label");
        sample.category = category;
        write_site(output, sample, true, LabelMode::category, false, nullptr);
        ++count;
    }
    if (labels.bad())
        throw std::runtime_error("Unable to finish reading the vector attributes");
    return count;
}

std::size_t geometry_sites(FILE *output, std::string &name, char *mapset,
                           bool vertices, std::optional<double> spacing,
                           LabelMode mode, bool as_double)
{
    Map_info vector{};
    const int level = Vect_open_old(&vector, name.data(), mapset);
    if (level != 2)
    {
        if (level > 0)
            Vect_close(&vector);
        throw std::runtime_error("Build vector topology with v.support before exporting sites");
    }
    std::unique_ptr<Map_info, decltype(&Vect_close)> opened(&vector, Vect_close);

    Categories categories{};
    const bool read_categories = mode != LabelMode::category;
    if (read_categories && G_read_vector_cats(name.data(), mapset, &categories) != 0)
        throw std::runtime_error("Unable to read the vector category labels");
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(
        read_categories ? &categories : nullptr, G_free_cats);

    const bool tagged = vertices || vector_has_tagged_points(vector);
    const VectorSiteSink write = [&](const VectorSiteSample &sample) {
        write_site(output, sample, tagged, mode, as_double, labels.get());
    };
    const std::size_t count = vertices ? sample_vector_vertices(vector, spacing, write) :
                                         sample_vector_points(vector, write);
    if (Vect_close(opened.release()) != 0)
        throw std::runtime_error("Unable to close the vector map");
    return count;
}

Flag *flag(char key, const char *description)
{
    Flag *option = G_define_flag();
    option->key = key;
    option->description = description;
    return option;
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Convert vector features to a GRASS site list.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Input vector map";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,site_lists,sites";
    output->description = "Output site list";

    Option *distance = G_define_option();
    distance->key = "dmax";
    distance->type = TYPE_DOUBLE;
    distance->description = "Maximum spacing between interpolated sites";

    const Flag *vertices = flag('a', "Output every vertex and node");
    const Flag *labels = flag('l', "Output area label points");
    const Flag *numeric = flag('c', "Use the numeric category label as a site attribute");
    const Flag *text = flag('C', "Use the text category label as a site attribute");
    const Flag *interpolate = flag('i', "Interpolate along lines when using -a");
    const Flag *as_double = flag('d', "Write the attribute as a double instead of a category");

    if (G_parser(argc, argv))
        return 1;

    try
    {
        std::string input_name(input->answer);
        char search_mapsets[] = "";
        char *mapset = G_find_vector(input_name.data(), search_mapsets);
        if (!mapset)
            throw std::runtime_error("Unable to find the input vector map");
        input_name.resize(std::char_traits<char>::length(input_name.c_str()));

        std::string output_name(output->answer);
        const std::string::size_type separator = output_name.find('@');
        if (separator != std::string::npos)
        {
            if (output_name.substr(separator + 1) != G_mapset())
                throw std::runtime_error("The site list must be in the current mapset");
            output_name.resize(separator);
        }
        if (output_name.find_first_of("/\\:") != std::string::npos ||
            G_legal_filename(output_name.data()) != 1)
            throw std::invalid_argument("Illegal site list name");

        std::optional<double> spacing;
        if (!labels->answer && vertices->answer && interpolate->answer)
        {
            // Use the smaller region resolution when dmax is omitted.
            Cell_head region{};
            G_get_window(&region);
            spacing = distance->answer ? std::atof(distance->answer) :
                                         std::min(region.ew_res, region.ns_res);
        }

        const LabelMode mode = numeric->answer ? LabelMode::number :
                               text->answer ? LabelMode::text : LabelMode::category;
        SiteFile result(output_name);
        const std::size_t count = labels->answer ?
            area_label_sites(result.stream(), input_name, mapset, output_name) :
            geometry_sites(result.stream(), input_name, mapset, vertices->answer,
                           spacing, mode, as_double->answer);
        result.publish();
        std::fprintf(stderr, "%zu sites generated\n", count);
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
