#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include "gis.h"
#include "gis_terminal.h"
#include "CC.h"
#include "geocentric_options.h"
#include "utm_stream.h"

namespace
{
bool horizontal_space(char character)
{
    return character == ' ' || character == '\t';
}

struct CoordinateLine
{
    std::string prefix, first, separator, second, suffix;

    explicit CoordinateLine(const std::string &line)
    {
        std::size_t position = 0;
        const auto take = [&](bool spaces) {
            const std::size_t start = position;
            while (position < line.size() && horizontal_space(line[position]) == spaces)
                position++;
            return line.substr(start, position - start);
        };
        prefix = take(true);
        first = take(false);
        separator = take(true);
        second = take(false);
        suffix = line.substr(position);
    }

    std::string replace_coordinates(const std::string &left, const std::string &right) const
    {
        return prefix + left + separator + right + suffix;
    }
};

bool starts_with_number(const std::string &token)
{
    const std::size_t first = !token.empty() && (token.front() == '-' || token.front() == '+');
    return first < token.size() && token[first] >= '0' && token[first] <= '9';
}

struct Converted
{
    double east_or_longitude = 0;
    double north_or_latitude = 0;
    int zone = 0;
    const char *error = nullptr;
    bool invalid = false;
};

Converted forward(std::string east, std::string north, int zone)
{
    Converted result;
    double longitude, latitude;
    if (!G_scan_easting(east.data(), &longitude, PROJECTION_LL) ||
        !G_scan_northing(north.data(), &latitude, PROJECTION_LL))
    {
        result.invalid = true;
        result.error = "invalid geographic coordinates";
        return result;
    }

    /* The coordinate library uses arc seconds and west-positive longitude. */
    result.zone = latitude < 0 ? -zone : zone;
    const int status = CC_ll2u(latitude * 3600, -longitude * 3600,
                              &result.east_or_longitude, &result.north_or_latitude, &result.zone);
    if (status == -1)
        result.error = latitude < 0 ? "too far south" : "too far north";
    else if (status == -2)
        result.error = "too far from center of UTM zone";
    return result;
}

Converted inverse(std::string east, std::string north, int zone)
{
    Converted result;
    double easting, northing;
    if (!G_scan_easting(east.data(), &easting, PROJECTION_UTM) ||
        !G_scan_northing(north.data(), &northing, PROJECTION_UTM))
    {
        result.invalid = true;
        result.error = "invalid UTM coordinates";
        return result;
    }

    double latitude, longitude;
    if (CC_u2ll_north(northing) < 0)
        result.error = zone < 0 ? "too far south" : "too far north";
    else if (CC_u2ll(easting, &latitude, &longitude) < 0)
        result.error = "too far from center of UTM zone";
    else
    {
        result.east_or_longitude = -longitude / 3600;
        result.north_or_latitude = latitude / 3600;
    }
    return result;
}

void report(std::size_t number, const std::string &line, const char *message, bool terminal)
{
    if (terminal)
        fprintf(stderr, "** %s **\n", message);
    else
        fprintf(stderr, "%s: ** line %zu <%s> %s **\n", G_program_name(), number, line.c_str(), message);
}

void print(const std::string &line, bool mirror)
{
    fprintf(stdout, "%s\n", line.c_str());
    if (mirror)
        fprintf(stderr, "%s\n", line.c_str());
}

void process_lines(bool forward_direction, int zone, bool reversed, bool notify_other,
                   bool notify_bad, bool show_zone, int coordinate_format)
{
    const bool terminal = gis_isatty(0);
    const bool mirror = terminal && !gis_isatty(1);
    if (terminal)
        fprintf(stderr, "Enter one coordinate pair per line, or <end> when done\n");

    std::size_t number = 0;
    std::string line;
    while (true)
    {
        if (terminal)
            fprintf(stderr, "> ");
        if (!std::getline(std::cin, line))
            break;
        number++;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const CoordinateLine record(line);
        if (terminal && record.first == "end" && record.second.empty())
            break;
        if (!starts_with_number(record.first) || !starts_with_number(record.second))
        {
            print(line, mirror);
            if (notify_other)
                report(number, line, "ignored", terminal);
            continue;
        }

        const std::string &east = reversed ? record.second : record.first;
        const std::string &north = reversed ? record.first : record.second;
        const Converted result = forward_direction ? forward(east, north, zone) : inverse(east, north, zone);
        if (result.error)
        {
            print(result.invalid ? line : record.replace_coordinates("-1", "-1"), mirror);
            if (notify_bad)
                report(number, line, result.error, terminal);
            continue;
        }

        char left[256], right[256];
        G_format_easting(result.east_or_longitude, left, coordinate_format);
        G_format_northing(result.north_or_latitude, right, coordinate_format);
        std::string first = reversed ? right : left;
        std::string second = reversed ? left : right;
        if (show_zone)
            second += " " + std::to_string(result.zone);
        print(record.replace_coordinates(first, second), mirror);
    }
}
}

int run_utm(int argc, char **argv, UtmDirection direction)
{
    G_gisinit(argv[0]);
    const bool forward = direction == UtmDirection::from_geographic;
    G_define_module()->description = forward ?
        "Converts geographic coordinates to Universal Transverse Mercator (UTM) coordinates." :
        "Converts Universal Transverse Mercator (UTM) coordinates to geographic coordinates.";
    Option *spheroid = G_define_option(), *zone_option = G_define_option();
    Option *input = G_define_option(), *output = G_define_option();
    spheroid->key = "spheroid";
    spheroid->type = TYPE_STRING;
    spheroid->required = YES;
    spheroid->options = spheroid_list();
    spheroid->description = "Reference spheroid (ellipsoid)";
    zone_option->key = "zone";
    zone_option->type = TYPE_INTEGER;
    zone_option->required = forward ? NO : YES;
    zone_option->options = forward ? "0-60" : "1-60";
    zone_option->description = "UTM zone";
    input->key = "input";
    input->type = TYPE_STRING;
    input->description = "Input file";
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Output file";

    Flag *reverse = G_define_flag(), *other = G_define_flag(), *quiet = G_define_flag();
    reverse->key = 'r';
    reverse->description = forward ? "Input uses latitude, longitude order" : "Input uses northing, easting order";
    other->key = 'o';
    other->description = "Flag other input lines as errors";
    quiet->key = 'w';
    quiet->description = "Suppress warnings for invalid coordinate lines";
    Flag *hide_zone = nullptr, *decimal = nullptr, *south = nullptr;
    if (forward)
    {
        hide_zone = G_define_flag();
        hide_zone->key = 'z';
        hide_zone->description = "Suppress printing the UTM zone";
    }
    else
    {
        south = G_define_flag();
        south->key = 's';
        south->description = "The specified zone is in the Southern Hemisphere";
        decimal = G_define_flag();
        decimal->key = 'd';
        decimal->description = "Output in decimal degrees";
    }

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    double ellipsoid, eccentricity;
    if (!G_get_ellipsoid_by_name(spheroid->answer, &ellipsoid, &eccentricity))
        G_fatal_error("Unknown spheroid [%s]", spheroid->answer);
    CC_u2ll_spheroid_parameters(ellipsoid, eccentricity);
    int zone = zone_option->answer ? atoi(zone_option->answer) : 0;
    if (!forward)
    {
        if (south->answer)
            zone = -zone;
        CC_u2ll_zone(zone);
    }
    if (input->answer && !freopen(input->answer, "r", stdin))
        G_fatal_error("Cannot open input file [%s]", input->answer);
    if (output->answer && !freopen(output->answer, "w", stdout))
        G_fatal_error("Cannot open output file [%s]", output->answer);

    const int format = forward ? PROJECTION_UTM : decimal->answer ? -1 : PROJECTION_LL;
    process_lines(forward, zone, reverse->answer, other->answer, !quiet->answer,
                  forward && !hide_zone->answer, format);
    return std::cin.bad() || ferror(stdout) || fflush(stdout) != 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
