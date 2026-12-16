/* ---------------------------------------------v.in.dxf3--------------------
	Programa para importar las coordenadas Z de los ficheros DXFs a los
ficheros de soporte "dig_att" de los mapas vectoriales de GRASS, generados por
v.in.dxf. Este programa es una reconversion a C de un programa creado en
1993 en GWBASIC para MS-DOS.
 ------------------------------------------------------ E. QUIROGA, 1995 -- */

#include "gis.h"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

struct Attribute {
    double x;
    double y;
    int z;
};

using LayerAttributes = std::map<std::string, std::vector<Attribute>>;

static void trim(std::string &value)
{
    const size_t first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        value.clear();
        return;
    }
    const size_t last = value.find_last_not_of(" \t\r");
    value = value.substr(first, last - first + 1);
}

template<class Number>
static bool number(const std::string &text, Number &result)
{
    std::istringstream value(text);
    if (!(value >> result))
        return false;
    value >> std::ws;
    return value.eof();
}

static bool read_attributes(std::istream &input, LayerAttributes &attributes)
{
    std::string code_text, value;
    std::string layer;
    bool new_section = false;
    bool entities = false;
    bool polyline = false;
    unsigned vertex = 0;
    std::optional<double> x, y;
    int elevation = 0;

    /* Parte principal del programa */
    while (std::getline(input, code_text)) {
        int code;
        if (!number(code_text, code) || !std::getline(input, value))
            return false;
        trim(value);

        if (code == 0) {
            /* Utilizando el segundo VERTICE para tomar las coordenadas */
            if (polyline && vertex == 2) {
                const LayerAttributes::iterator selected = attributes.find(layer);
                if (selected != attributes.end()) {
                    if (!x || !y)
                        return false;
                    selected->second.push_back({*x, *y, elevation});
                }
            }

            /* Buscando la seccion ENTITIES */
            if (value == "SECTION") {
                new_section = true;
                entities = false;
            }
            else if (value == "ENDSEC") {
                if (polyline)
                    return false;
                entities = false;
            }
            else if (entities) {
                /* Buscando la seccion POLYLINE */
                if (value == "POLYLINE") {
                    if (polyline)
                        return false;
                    polyline = true;
                    vertex = 0;
                    layer.clear();
                }
                else if (value == "VERTEX" && polyline) {
                    ++vertex;
                    if (vertex == 2) {
                        x.reset();
                        y.reset();
                        elevation = 0;
                    }
                }
                else if (value == "SEQEND") {
                    polyline = false;
                }
                else if (polyline) {
                    return false;
                }
            }
        }
        else if (new_section && code == 2) {
            entities = value == "ENTITIES";
            new_section = false;
        }
        else if (polyline && vertex == 0 && code == 8) {
            layer = value;
        }
        else if (polyline && vertex == 2 && attributes.count(layer)) {
            /* Captura de las coordenadas X, Y y Z */
            if (code != 10 && code != 20 && code != 30)
                continue;
            double coordinate;
            if (!number(value, coordinate) || !std::isfinite(coordinate))
                return false;
            if (code == 10)
                x = coordinate;
            else if (code == 20)
                y = coordinate;
            else {
                const double category = std::trunc(coordinate);
                if (category < std::numeric_limits<int>::min() ||
                    category > std::numeric_limits<int>::max())
                    return false;
                elevation = static_cast<int>(category);
            }
        }
    }
    return input.eof() && !polyline;
}

int main(int argc, char *argv[])
{
    /* Interfaz de commandos de GRASS */
    G_gisinit(argv[0]);
    struct GModule *module = G_define_module();
    module->description =
        "Converts the Z values of DXF files to attribute GRASS vector file format.";

    struct Option *dxf_opt = G_define_option();
    dxf_opt->key = "dxf";
    dxf_opt->type = TYPE_STRING;
    dxf_opt->required = YES;
    dxf_opt->description = "DXF input file";

    struct Option *line_opt = G_define_option();
    line_opt->key = "lines";
    line_opt->type = TYPE_STRING;
    line_opt->multiple = YES;
    line_opt->description = "DXF layers with line data";

    if (G_parser(argc, argv)) {
        /* extra_help (); */
        return EXIT_FAILURE;
    }

    /* Abrir el fichero DXF especificado */
    std::ifstream input(dxf_opt->answer);
    if (!input)
        G_fatal_error("Cannot open <%s> for DXF input", dxf_opt->answer);

    /* Coger como prefijo el nombre del fichero DXF */
    const std::string base = std::filesystem::path(dxf_opt->answer).stem().string();
    /* printf("%s\n",basename); */

    LayerAttributes attributes;
    for (char **layer = line_opt->answers; layer && *layer; ++layer)
        attributes.try_emplace(*layer);

    if (!read_attributes(input, attributes))
        G_fatal_error("Invalid DXF contour records in <%s>", dxf_opt->answer);

    /* Abrir los ficheros de salida de las distintas Layers */
    for (const std::pair<const std::string, std::vector<Attribute>> &layer : attributes) {
        std::string name = base + "." + layer.first;
        FILE *output = G_fopen_new("dig_att", name.data());
        /* fout[i] = fopen(nfout,"w"); */
        if (!output)
            G_fatal_error("Cannot create attributes for <%s>", name.c_str());

        /* Impresion de las coordenadas la fichero dig_att */
        for (const Attribute &point : layer.second) {
            if (fprintf(output, "L %f %f %d \n", point.x, point.y, point.z) < 0) {
                fclose(output);
                G_fatal_error("Cannot write attributes for <%s>", name.c_str());
            }
        }
        if (fclose(output) != 0)
            G_fatal_error("Cannot close attributes for <%s>", name.c_str());
    }

    return EXIT_SUCCESS;
}
