#pragma once

#include <cstdio>
#include <string>

std::string mapinfo_projection(int projection, int datum, int zone);
bool write_mapinfo_header(FILE *output, const std::string &coordinate_system, bool categories);
