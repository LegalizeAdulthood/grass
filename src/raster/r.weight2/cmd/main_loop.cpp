#include "gis.h"
#include "local_proto.h"
#include "rule.h"
#include "run_command.h"

#include <cctype>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {
struct Layer {
    std::string name;
    std::string mapset;
    RULE *rules = nullptr;
    RULE *tail = nullptr;
    Categories categories{};
};

std::string command_path(const char *command)
{
    return std::string(G_gisbase()) + "/" + GRASS_COMMAND_DIRECTORY +
           "/" + command + GRASS_EXECUTABLE_SUFFIX;
}
}

int main_loop(const char *result, int action, std::string &title)
{
    constexpr std::size_t max_layers = 6;
    const bool terminal = stdin_is_terminal();
    std::vector<Layer> layers;
    char buf[512];
    char empty[] = "";

    while (input(buf, layers.empty() ? "" : layers.back().name.c_str())) {
        G_squeeze(buf);
        if (!*buf)
            continue;

        /* If a new file name was supplied, finish the previous layer. */
        const char *first = (buf[0] == '-') ? buf + 1 : buf;
        if (!std::isdigit(static_cast<unsigned char>(*first))) {
            std::string name(buf);
            if (name.size() > 1 && (name.front() == '\'' || name.front() == '"') &&
                name.back() == name.front())
                name = name.substr(1, name.size() - 2);
            if (name == "list") {
                G_list_element("cell", "raster", "", nullptr);
                continue;
            }

            /* If there are too many files, allow the interactive user to end. */
            if (layers.size() == max_layers) {
                fprintf(stderr, "Maximum of %zu files exceeded\n", max_layers);
                if (!terminal)
                    return 1;
                fprintf(stderr, "  -> 'end' or 'exit'\n");
                continue;
            }

            char *mapset = G_find_cell(name.data(), empty);
            if (!mapset) {
                if (!terminal)
                    G_fatal_error("Map layer '%s' not found", name.c_str());
                fprintf(stderr, "Map layer '%s' not found\n", name.c_str());
                continue;
            }
            layers.push_back(Layer{});
            Layer &layer = layers.back();
            layer.name = name.c_str();
            layer.mapset = mapset;
            G_init_cats(0, empty, &layer.categories);
            continue;
        }

        if (layers.empty()) {
            if (!terminal)
                G_fatal_error("No data layer defined");
            fprintf(stderr, "No data layer defined. Format: layer=cellfile\n");
            continue;
        }

        Layer &layer = layers.back();
        if (parse_weight(buf) < 0 ||
            parse(buf, &layer.rules, &layer.tail, &layer.categories) < 0) {
            if (!terminal)
                G_fatal_error("%s - invalid weight rule", buf);
            fprintf(stderr, "illegal weight rule. ignored\n");
        }
    }

    if (layers.empty())
        G_fatal_error("No data layer defined");

    std::vector<std::string> temp_names;
    std::string expression = std::string(result) + " = ";
    title = "weighted overlay of ";
    for (Layer &layer : layers) {
        if (&layer != &layers.front()) {
            expression += action == 2 ? " * " : " + ";
            title += ",";
        }
        title += layer.name;
        std::string qualified = layer.name + "@" + layer.mapset;

        /* If the layer has no rules, use the original raster. */
        if (layer.rules) {
            char *path = G_tempfile();
            std::string temp_name = "WEIGHT." + std::filesystem::path(path).filename().string();
            G_free(path);
            std::string temp_title = "Weight temp " + std::to_string(temp_names.size() + 1);
            reclass(layer.name.data(), layer.mapset.data(), temp_name.data(),
                    layer.rules, &layer.categories, temp_title.data());
            while (layer.rules) {
                RULE *next = layer.rules->next;
                G_free(layer.rules);
                layer.rules = next;
            }
            qualified = temp_name + "@" + G_mapset();
            temp_names.push_back(temp_name);
        } else {
            G_free_cats(&layer.categories);
        }

        expression += "'" + qualified + "'";
    }

    /* Keep arguments unescaped for the process launcher and retain their quotes
       as part of the map algebra expression. */
    const std::string calculator = command_path("r.mapcalc");
    const int status = run_command(calculator, {calculator, expression});

    /* Remove generated rasters without removing any original input layers. */
    const std::string remove = command_path("g.remove");
    int cleanup_status = 0;
    for (const std::string &temporary : temp_names)
        if (run_command(remove, {remove, "rast=" + temporary}) != 0)
            cleanup_status = 1;

    return status != 0 ? status : cleanup_status;
}
