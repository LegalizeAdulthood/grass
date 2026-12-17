#ifndef GRASS_MAPINFO_MIF_ATTRIBUTES_H
#define GRASS_MAPINFO_MIF_ATTRIBUTES_H

#include "mif_points.h"

struct MifAttributes
{
    std::vector<double> numbers;
    std::vector<std::string> text;
};

std::vector<MifAttributes> read_mid_attributes(std::istream &input,
                                               const MifHeader &header);

#endif
