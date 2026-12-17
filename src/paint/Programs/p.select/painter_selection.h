#pragma once

#include <string>
#include <vector>

std::vector<std::string> list_painters();
int select_painter(char *name, bool quiet);
bool show_current_painter();
