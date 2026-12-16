#ifndef GRASS_VECTOR_ATLAS_IMPORT_H
#define GRASS_VECTOR_ATLAS_IMPORT_H

#include <cstdio>
#include <string>

int Vimport1(const char *input, char *map_name);
int Vimport2(const char *input, char *map_name);
int isle(const char *input, const char *output);
int grfix(const char *input, const char *output, const char *temporary);

bool atlas_header(const std::string &record, std::string &label, int &count);
bool atlas_coordinate(const char *record, double &x, double &y);

#endif
