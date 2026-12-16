#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

#include "vector_coordinate_output.h"
#include "vector_projection.h"
#include "vector_interchange.h"

namespace fs = std::filesystem;

namespace {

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

dig_head projected_header(dig_head &source, const VectorProjection &projection,
                          const std::string &name)
{
    /* Read and write the header information. */
    dig_head header = {};
    Vect_copy_head_data(&source, &header);
    header.plani_zone = projection.zone();
    G_strncpy(header.your_name, name.c_str(), sizeof(header.your_name) - 1);
    char month[4];
    int day, year;
    if (sscanf(G_date(), "%*s%3s%d%*s%d", month, &day, &year) == 3)
        snprintf(header.date, sizeof(header.date), "%s %d %d", month, day, year % 100);
    return header;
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
    const VectorCoordinates transform = [&](double &x, double &y) {
        return input_projection->project_to(output_projection, x, y);
    };
    VectorCoordinateOutput stage(output_name);
    fprintf(stderr, "\nCreating projected vector files...\n");
    const dig_head metadata = projected_header(source.head, output_projection, output_name);
    const dig_head bounds = stage.prepare(source, input_mapset, input_name, metadata, transform);
    input_vector.reset();

    create_region_if_missing(output_mapset, bounds);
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
