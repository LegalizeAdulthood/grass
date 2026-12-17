#ifndef GRASS_RECTIFICATION_MENU_H
#define GRASS_RECTIFICATION_MENU_H

#include "rectification.h"

int ask_window(Cell_head *window);
int choose_rectification_number(const std::string &prompt, int maximum);
std::vector<RectificationOutput> choose_rectification_rasters(const Ref &imagery,
                                                             TargetLocation &target);
bool edit_rectification_region(Cell_head &window);

#endif
