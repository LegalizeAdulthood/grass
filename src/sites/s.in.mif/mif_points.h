#ifndef GRASS_MAPINFO_MIF_POINTS_H
#define GRASS_MAPINFO_MIF_POINTS_H

#include <filesystem>
#include <istream>
#include <string>
#include <vector>

struct MifPaths
{
    std::filesystem::path geometry;
    std::filesystem::path attributes;
    std::string name;
};

struct MifField
{
    std::string name;
    std::string type;
    bool numeric;
};

struct MifPoint
{
    double east;
    double north;
};

struct MifHeader
{
    char delimiter = ',';
    std::string version;
    std::string charset;
    std::string coordinates;
    std::vector<MifField> fields;
};

MifPaths mif_paths(const std::filesystem::path &input);
MifHeader read_mif_header(std::istream &input);
std::vector<MifPoint> read_mif_points(std::istream &input);

#endif
