/*
* Name
* 	s.proj -- convert a sites file to a new geographic projection.
*
* Usage:
*	s.proj input=name location=name [output=name] [mapset=name]
*		  [dbase=name]
*
*
* Description:
*	s.proj converts a sites list to a new geographic projection.
*       It reads a sites list from a different location, projects it
*	and writes it out to the current location.
*
*
* Parameters:
*
*	input   	input sites list
*	location   	location of input
*	output		output sites list
*	mapset		mapset of input
*	dbase		database of input
*
* Notes: G_projection() is used by G_site_put and G_site_get for formating
* reads and writes, so have to cache or switch env for each read/write.
*
*/


#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

#include "gis.h"
#include "site.h"
#include "site_file.h"
#include "vector_projection.h"

namespace
{
void require_name(std::string &name)
{
    if (name.find_first_of("/\\:") != std::string::npos ||
        G_legal_filename(name.data()) != 1)
        throw std::runtime_error("Invalid GRASS name: " + name);
}

int project_sites(const Option &input, const Option &location, const Option &mapset,
                  const Option &database, const Option &output, bool list)
{
    std::string name = input.answer ? input.answer : "";
    std::string source_location = location.answer;
    std::string source_mapset = mapset.answer ? mapset.answer : G_mapset();
    const std::string source_database = database.answer ? database.answer : G_gisdbase();
    const std::filesystem::path current_location = G_location_path();

    require_name(source_location);
    require_name(source_mapset);
    if (!list)
    {
        if (name.empty())
            throw std::runtime_error("An input sites list is required");
        require_name(name);
    }
    std::error_code error;
    if (std::filesystem::equivalent(
            std::filesystem::path(source_database) / source_location, current_location, error))
        throw std::runtime_error("Input and output locations must differ");

    std::unique_ptr<FILE, decltype(&fclose)> source(nullptr, fclose);
    std::unique_ptr<VectorProjection> input_projection;
    Cell_head input_region{};
    {
        // Select the source environment to read its projection and open the sites list.
        const SourceVectorEnvironment selected(source_database, source_location, source_mapset);
        const int permissions = G_mapset_permissions(source_mapset.data());
        if (permissions <= 0)
            throw std::runtime_error("Cannot access source mapset: " + source_mapset);

        if (list)
            return G_list_element("site_lists", "sites", source_mapset.data(), nullptr);

        if (!G_find_file2("site_lists", name.data(), source_mapset.data()))
            throw std::runtime_error("Sites list not found in source mapset: " + name);

        if (G_get_default_window(&input_region) <= 0 || input_region.proj == PROJECTION_XY)
            throw std::runtime_error("Source location needs a geographic projection");
        input_projection = std::make_unique<VectorProjection>("input");
        source.reset(G_sites_open_old(name.data(), source_mapset.data()));
        if (!source)
            throw std::runtime_error("Cannot open source sites list: " + name);
    }

    VectorProjection output_projection("output");
    input_projection->print_parameters(output_projection);
    const int projection = G_projection();

    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(source.get(), &dimensions, &category, &strings, &numbers) != 0)
        throw std::runtime_error("Cannot identify the input sites list format");
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Cannot allocate sites record");

    SiteFile destination(output.answer ? output.answer : name);
    Site_head header{};
    G_site_get_head(source.get(), &header);
    const std::unique_ptr<char, decltype(&G_free)> old_name(header.name, G_free);
    const std::unique_ptr<char, decltype(&G_free)> description(header.desc, G_free);
    const std::unique_ptr<char, decltype(&G_free)> form(header.form, G_free);
    const std::unique_ptr<char, decltype(&G_free)> labels(header.labels, G_free);
    const std::unique_ptr<char, decltype(&G_free)> time_string(header.stime, G_free);
    const std::unique_ptr<TimeStamp, decltype(&G_free)> timestamp(header.time, G_free);
    std::string projected_name = destination.name();
    header.name = projected_name.data();
    if (G_site_put_head(destination.stream(), &header) != 0)
        throw std::runtime_error("Cannot write output sites header");

    long count = 0;
    int result = 0;
    // Use the source projection to parse coordinates and the destination to write them.
    while ((result = G_site_get_with_projection(source.get(), site.get(), input_region.proj)) == 0)
    {
        if (!input_projection->project_to(output_projection, site->east, site->north))
            throw std::runtime_error("Cannot project site " + std::to_string(count + 1));
        if (G_site_put_with_projection(destination.stream(), site.get(), projection) != 0)
            throw std::runtime_error("Cannot write projected site");
        if (++count % 1000 == 0)
            fprintf(stderr, "%10ld sites\r", count);
    }
    if (result != EOF || ferror(source.get()))
        throw std::runtime_error("Cannot read input sites record");
    destination.publish();
    fprintf(stderr, "%10ld sites projected\n", count);
    return EXIT_SUCCESS;
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Reproject a sites list from another location.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->description = "Input sites list";

    Option *location = G_define_option();
    location->key = "location";
    location->type = TYPE_STRING;
    location->required = YES;
    location->description = "Location containing the input sites list";

    Option *mapset = G_define_option();
    mapset->key = "mapset";
    mapset->type = TYPE_STRING;
    mapset->description = "Mapset containing the input sites list";

    Option *database = G_define_option();
    database->key = "dbase";
    database->type = TYPE_STRING;
    database->description = "Path to the GRASS database of the input location";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Output sites list";

    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List sites files in the input location and exit";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        return project_sites(*input, *location, *mapset, *database, *output, list->answer != 0);
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
