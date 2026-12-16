#pragma once

#include <cstddef>
#include <cstdio>
#include <istream>

/* flip.cpp */
bool flip(std::istream &input, FILE *output, int rows, char *row_buffer,
          std::size_t row_size);
/* main.cpp */
int scan_int(struct Option *option, int *value);
