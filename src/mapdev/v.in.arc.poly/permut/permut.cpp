/* Begin program permut.c */
/* usage: permut file.ply tempfile */

#include <cmath>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<double, double>;

struct Ring {
    int id;
    std::vector<Point> vertices;

    bool closed() const
    {
        return vertices.front() == vertices.back();
    }
};

struct PreviousRing {
    size_t index;
    size_t vertex;
};

static bool read_rings(std::istream &input, std::vector<Ring> &rings)
{
    /* Read each polygon and its vertices in the source order. */
    Ring ring = {};
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream fields(line);
        std::string first;
        if (!(fields >> first))
            continue;

        std::string extra;
        if (first == "END") {
            if (fields >> extra)
                return false;
            if (ring.id == 0)
                return true;
            if (ring.vertices.size() < 3)
                return false;
            rings.push_back(std::move(ring));
            ring = {};
        }
        else if (ring.id == 0) {
            std::istringstream id(first);
            if (!(id >> ring.id) || !id.eof() || ring.id < 1 || (fields >> extra))
                return false;
        }
        else {
            std::string second;
            if (!(fields >> second) || (fields >> extra))
                return false;
            std::string coordinates = first + ' ' + second;
            for (char &c : coordinates)
                if (c == 'D' || c == 'd')
                    c = 'e';
            std::istringstream numbers(coordinates);
            Point point;
            if (!(numbers >> point.first >> point.second) || !numbers.eof() ||
                !std::isfinite(point.first) || !std::isfinite(point.second))
                return false;
            ring.vertices.push_back(point);
        }
    }
    return false;
}

static bool assign_start(size_t ring, const std::vector<Ring> &rings,
                         std::map<Point, size_t> &used, std::vector<size_t> &starts)
{
    /* Find identical nodes and follow earlier closed rings when they can move. */
    std::deque<size_t> pending = {ring};
    std::map<size_t, PreviousRing> previous = {{ring, {ring, 0}}};
    while (!pending.empty()) {
        const size_t current = pending.front();
        pending.pop_front();
        const std::vector<Point> &vertices = rings[current].vertices;
        for (size_t vertex = 0; vertex + 1 < vertices.size(); ++vertex) {
            const Point &point = vertices[vertex];
            const std::map<Point, size_t>::iterator owner = used.find(point);
            if (owner == used.end()) {
                /* Perform the permutations along the path to this free start. */
                size_t destination = current;
                size_t selected = vertex;
                for (;;) {
                    starts[destination] = selected;
                    used[rings[destination].vertices[selected]] = destination;
                    if (destination == ring)
                        return true;
                    const PreviousRing &parent = previous.at(destination);
                    destination = parent.index;
                    selected = parent.vertex;
                }
            }
            if (rings[owner->second].closed() &&
                previous.emplace(owner->second, PreviousRing{current, vertex}).second)
                pending.push_back(owner->second);
        }
    }

    return false;
}

static bool choose_starts(const std::vector<Ring> &rings,
                          std::vector<size_t> &starts)
{
    /* An open polygon cannot move its start without changing its edges. */
    std::map<Point, size_t> used;
    for (size_t index = 0; index < rings.size(); ++index)
        if (!rings[index].closed() &&
            !used.emplace(rings[index].vertices.front(), index).second)
            return false;

    for (size_t index = 0; index < rings.size(); ++index)
        if (rings[index].closed() && !assign_start(index, rings, used, starts))
            return false;

    return true;
}

static bool write_rings(const std::filesystem::path &path,
                        const std::vector<Ring> &rings,
                        const std::vector<size_t> &starts)
{
    /* Write each polygon in its original order with its selected start. */
    std::ofstream output(path);
    if (!output)
        return false;

    output << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (size_t index = 0; index < rings.size(); ++index) {
        const Ring &ring = rings[index];
        output << ring.id << '\n';
        const size_t count = ring.vertices.size();
        const size_t cycle = ring.closed() ? count - 1 : count;
        for (size_t vertex = 0; vertex < count; ++vertex) {
            const Point &point = ring.vertices[(starts[index] + vertex) % cycle];
            output << point.first << ' ' << point.second << '\n';
        }
        output << "END\n";
    }
    output << "END\n";
    output.close();
    return static_cast<bool>(output);
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        std::cerr << "Usage: permut file.ply tempfile\n";
        return 1;
    }

    const std::filesystem::path source(argv[1]), scratch(argv[2]);
    std::error_code error;
    if (std::filesystem::equivalent(source, scratch, error)) {
        std::cerr << "Use a different temporary path for " << source << '\n';
        return 1;
    }

    std::ifstream input(source);
    std::vector<Ring> rings;
    if (!input || !read_rings(input, rings)) {
        std::cerr << "Cannot read ARC polygon rings from " << source << '\n';
        return 1;
    }
    input.close();

    std::vector<size_t> starts(rings.size(), 0);
    if (!choose_starts(rings, starts)) {
        std::cerr << "Cannot assign distinct starting nodes to the ARC polygons\n";
        return 1;
    }

    bool changed = false;
    for (const size_t start : starts)
        changed |= start != 0;
    if (!changed)
        return 0;

    if (!write_rings(scratch, rings, starts)) {
        std::cerr << "Cannot write ARC polygon rings to " << scratch << '\n';
        return 1;
    }

    /* Replace the input only after the complete temporary file was written. */
    std::filesystem::rename(scratch, source, error);
    if (error) {
        std::cerr << "Cannot replace " << source << ": " << error.message() << '\n';
        return 1;
    }
    return 0;
}
