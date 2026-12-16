#ifndef GRASS_MAPSETS_EXTERNS_H
#define GRASS_MAPSETS_EXTERNS_H

#include <string>
#include <vector>

#ifdef MAIN
std::vector<std::string> mapset_name;
std::vector<std::size_t> curr_mapset;
#else
extern std::vector<std::string> mapset_name;
extern std::vector<std::size_t> curr_mapset;
#endif

#endif
