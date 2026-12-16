#pragma once

#include <string>
#include <vector>

#include "Vect.h"

void write_scs_dlg_head(struct Map_info *map, FILE *output);
void write_scs_dlg_areas(struct Map_info *map, FILE *output,
                         struct Categories *cats, std::vector<std::string> &labels);
void write_scs_dlg_lines(struct Map_info *map, FILE *output,
                         struct Categories *cats, std::vector<std::string> &labels);
void add_scs_dlg_label(std::vector<std::string> &labels, struct Categories *cats,
                      int index, int category, const char *element);
