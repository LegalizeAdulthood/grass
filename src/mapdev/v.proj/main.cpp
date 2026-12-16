#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

#include "reproject.h"
#include "vector_interchange.h"

namespace fs = std::filesystem;

namespace {

constexpr std::array<const char *, 3> vector_elements = {"dig_att", "dig_cats", "dig"};

struct VectorStage
{
    fs::path mapset;
    std::string name;
    std::string final_name;
    std::array<bool, vector_elements.size()> published = {};
    bool complete = false;

    ~VectorStage()
    {
        std::error_code ignored;
        for (std::size_t i = 0; i < vector_elements.size(); ++i) {
            const fs::path element = mapset / vector_elements[i];
            fs::remove(element / name, ignored);
            if (!complete && published[i])
                fs::remove(element / final_name, ignored);
        }
    }

    void publish()
    {
        /* Make the attribute files available before publishing the vector itself. */
        for (std::size_t i = 0; i < vector_elements.size(); ++i) {
            const fs::path element = mapset / vector_elements[i];
            const fs::path staged = element / name;
            if (!fs::exists(staged))
                continue;
            const fs::path destination = element / final_name;
            std::error_code error;
            fs::create_hard_link(staged, destination, error);
            if (error)
                fs::copy_file(staged, destination);
            published[i] = true;
        }
        complete = true;
    }
};

void require_component(std::string &component)
{
    if (component.find_first_of("/\\:") != std::string::npos ||
        G_legal_filename(component.data()) != 1)
        throw std::runtime_error("Illegal GRASS name <" + component + ">");
}

void create_region_if_missing(const fs::path &mapset, const dig_head &bounds)
{
    if (fs::exists(mapset / "WIND"))
        return;

    Cell_head region = {};
    G_get_default_window(&region);
    if (bounds.E > bounds.W && bounds.N > bounds.S) {
        region.north = bounds.N + region.ns_res;
        region.south = bounds.S - region.ns_res;
        region.east = bounds.E + region.ew_res;
        region.west = bounds.W - region.ew_res;
        if (const char *problem = G_adjust_Cell_head(&region, 0, 0))
            throw std::runtime_error(problem);
    }
    if (G_put_window(&region) < 0)
        throw std::runtime_error("Unable to create a region in the output mapset");
}

void copy_optional_elements(const fs::path &source_mapset, const std::string &input,
                            VectorStage &stage, VectorProjection &from, VectorProjection &to)
{
    const fs::path attributes = source_mapset / "dig_att" / input;
    if (fs::exists(attributes)) {
        fprintf(stderr, "\nCreating attribute file...\n");
        std::ifstream input_file(attributes);
        std::unique_ptr<FILE, decltype(&fclose)> output_file(
            G_fopen_new("dig_att", stage.name.data()), fclose);
        if (!input_file || !output_file ||
            !reproject_vector_attributes(input_file, output_file.get(), from, to) ||
            fclose(output_file.release()) != 0)
            throw std::runtime_error("Unable to reproject the vector attributes");
    }

    /* Copy category labels without changing their contents. */
    const fs::path categories = source_mapset / "dig_cats" / input;
    if (fs::exists(categories)) {
        fprintf(stderr, "\nCreating category file...\n");
        G_make_mapset_element("dig_cats");
        fs::copy_file(categories, stage.mapset / "dig_cats" / stage.name);
    }
}

int run_projection(const Option &input, const Option &location, const Option &mapset,
                   const Option &database, const Option &output, bool list, bool support)
{
    const std::string current_mapset = G_mapset();
    const fs::path current_location = G_location_path();
    const fs::path output_mapset = current_location / current_mapset;
    const std::string source_database = database.answer ? database.answer : G_gisdbase();
    std::string source_location = location.answer;
    std::string source_mapset = mapset.answer ? mapset.answer : current_mapset;
    require_component(source_location);

    std::string input_name;
    std::string output_name;
    if (!list) {
        if (!input.answer)
            throw std::runtime_error("Specify the input vector map name");
        input_name = input.answer;
        const std::string::size_type input_at = input_name.find('@');
        if (input_at != std::string::npos) {
            const std::string qualifier = input_name.substr(input_at + 1);
            if (mapset.answer && source_mapset != qualifier)
                throw std::runtime_error("The input name and mapset option specify different mapsets");
            source_mapset = qualifier;
            input_name.resize(input_at);
        }
        require_component(input_name);

        output_name = output.answer ? output.answer : input_name;
        const std::string::size_type output_at = output_name.find('@');
        if (output_at != std::string::npos) {
            if (output_name.substr(output_at + 1) != current_mapset)
                throw std::runtime_error("Output vector must be in the current mapset");
            output_name.resize(output_at);
        }
        require_component(output_name);
        if (G_find_vector2(output_name.data(), G_mapset()))
            throw std::runtime_error("Vector <" + output_name + "> already exists");
    }
    require_component(source_mapset);

    std::error_code error;
    if (fs::equivalent(fs::path(source_database) / source_location, current_location, error))
        throw std::runtime_error("Input and output locations must differ");

    Map_info source = {};
    std::unique_ptr<Map_info, decltype(&Vect_close)> input_vector(nullptr, Vect_close);
    std::unique_ptr<VectorProjection> input_projection;
    fs::path input_mapset;
    {
        /* Select the source GIS environment, then restore the destination on exit. */
        const SourceVectorEnvironment selected(source_database, source_location, source_mapset);
        if (G_mapset_permissions(source_mapset.data()) < 0)
            throw std::runtime_error("Mapset <" + source_mapset + "> not found in <" + source_location + ">");

        if (list) {
            fprintf(stderr, "Checking location %s, mapset %s:\n", source_location.c_str(),
                    source_mapset.c_str());
            G_list_element("dig", "vector", source_mapset.data(), nullptr);
            return 0;
        }

        if (!G_find_vector2(input_name.data(), source_mapset.data()))
            throw std::runtime_error("Vector <" + input_name + "> not found in <" + source_mapset + ">");
        input_projection = std::make_unique<VectorProjection>("input");
        Vect_set_open_level(1);
        if (Vect_open_old(&source, input_name.data(), source_mapset.data()) < 1)
            throw std::runtime_error("Unable to open the input vector");
        input_vector.reset(&source);
        input_mapset = fs::path(G_location_path()) / source_mapset;
    }

    VectorProjection output_projection("output");
    input_projection->print_parameters(output_projection);

    /* Stage the geometry and attributes before making the output map visible. */
    const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
    const std::string staged_name = "vproj-" + fs::path(temporary.get()).filename().string();
    for (const char *element : vector_elements)
        if (fs::exists(output_mapset / element / staged_name))
            throw std::runtime_error("Temporary vector name is already in use");

    VectorStage stage = {output_mapset, staged_name, output_name};
    Map_info destination = {};
    if (Vect_open_new(&destination, stage.name.data()) < 1)
        throw std::runtime_error("Unable to create the staged vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> output_vector(&destination, Vect_close);

    fprintf(stderr, "\nCreating dig file...\n");
    if (!reproject_vector_features(source, destination, *input_projection, output_projection,
                                   output_name.c_str()) || Vect_close(output_vector.release()) != 0)
        throw std::runtime_error("Unable to reproject the vector geometry");
    input_vector.reset();

    copy_optional_elements(input_mapset, input_name, stage, *input_projection, output_projection);
    create_region_if_missing(output_mapset, destination.head);
    stage.publish();

    /* Run v.support on the new vector only when requested. */
    if (support)
        return run_vector_interchange("v.support", {"map=" + output_name});

    fprintf(stderr, "\nRun v.support on <%s> before using its topology.\n", output_name.c_str());
    return 0;
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Changes the projection of a vector map from another location.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->description = "Input vector map";

    Option *location = G_define_option();
    location->key = "location";
    location->type = TYPE_STRING;
    location->required = YES;
    location->description = "Location containing the input vector map";

    Option *mapset = G_define_option();
    mapset->key = "mapset";
    mapset->type = TYPE_STRING;
    mapset->description = "Mapset containing the input vector map";

    Option *database = G_define_option();
    database->key = "dbase";
    database->type = TYPE_STRING;
    database->description = "Path to the GRASS database of the input location";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Output vector map";

    Flag *support = G_define_flag();
    support->key = 's';
    support->description = "Run v.support on the new vector map";

    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List vector files in the input location and exit";

    if (G_parser(argc, argv))
        return 1;

    try {
        return run_projection(*input, *location, *mapset, *database, *output,
                              list->answer != 0, support->answer != 0);
    }
    catch (const std::exception &failure) {
        fprintf(stderr, "%s\n", failure.what());
        return 1;
    }
}
