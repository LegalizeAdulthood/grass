/* Begin program in_arc.c */
/* usage: in_arc file.ply outfile */

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static bool coordinate(const std::string &text)
{
    std::string exponent = text;
    for (char &c : exponent)
        if (c == 'D' || c == 'd')
            c = 'e';
    std::istringstream parser(exponent);
    double value;
    return (parser >> value) && parser.eof() && std::isfinite(value);
}

static bool extract(std::istream &input, std::ostream &polygons,
                    std::ostream &points, std::ostream &labels)
{
    size_t next_id = 1;
    bool reading_polygon = false;
    bool skip_polygon = false;
    size_t vertices = 0;
    std::string line;
    while (std::getline(input, line)) {
        for (char &c : line)
            if (c == ',')
                c = ' ';

        std::istringstream fields(line);
        std::vector<std::string> values;
        for (std::string value; fields >> value;)
            values.push_back(value);
        if (values.empty())
            continue;

        if (values.size() == 1 && values.front() == "END") {
            if (!reading_polygon) {
                polygons << "END\n";
                points << "END\n";
                labels << "END\n";
                return true;
            }

            if (!skip_polygon) {
                if (vertices < 3)
                    return false;
                polygons << "END\n";
                ++next_id;
            }
            reading_polygon = false;
            continue;
        }

        if (!reading_polygon) {
            std::istringstream id_text(values.front());
            int id;
            if (!(id_text >> id) || !id_text.eof() ||
                (values.size() != 1 && values.size() != 3))
                return false;

            reading_polygon = true;
            skip_polygon = id == -99999;
            vertices = 0;
            if (skip_polygon)
                continue;

            polygons << next_id << '\n';
            labels << next_id << ' ' << id << ' ' << id << '\n';
            if (values.size() == 3) {
                if (!coordinate(values[1]) || !coordinate(values[2]))
                    return false;
                points << next_id << ' ' << values[1] << ' ' << values[2] << '\n';
            }
        }
        else if (!skip_polygon) {
            if (values.size() != 2 || !coordinate(values[0]) || !coordinate(values[1]))
                return false;
            polygons << values[0] << ' ' << values[1] << '\n';
            ++vertices;
        }
    }

    return false;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        std::cerr << "Usage: in_arc file.ply outfile\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open polygon input " << argv[1] << '\n';
        return 1;
    }

    const std::string output(argv[2]);
    std::ofstream polygons(output + ".ply");
    std::ofstream points(output + ".pnt");
    std::ofstream labels(output + ".txt");
    if (!polygons || !points || !labels) {
        std::cerr << "Cannot create polygon interchange files at " << output << '\n';
        return 1;
    }

    if (!extract(input, polygons, points, labels)) {
        std::cerr << "Invalid ARC polygon interchange file " << argv[1] << '\n';
        return 1;
    }

    polygons.close();
    points.close();
    labels.close();
    return polygons && points && labels ? 0 : 1;
}

/* end in_arc.c */
