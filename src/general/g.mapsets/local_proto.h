#ifndef GRASS_MAPSETS_LOCAL_PROTO_H
#define GRASS_MAPSETS_LOCAL_PROTO_H

#include <cstdio>
#include <string>
#include <vector>

int display_available_mapsets(int verbose, std::FILE *output = stdout);
int display_mapset_path(int verbose);
int get_available_mapsets(void);
int get_mapset_path(std::vector<std::size_t> &choices);
int set_mapset_path(const std::vector<std::size_t> &choices);
bool scan_int(const std::string &value, int &number);
int write_mapset_path(std::vector<std::string> names);

#endif
