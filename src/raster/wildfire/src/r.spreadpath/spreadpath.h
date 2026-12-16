#pragma once

#include "point.h"

void insert(POINT **present, int row, int col, int backrow, int backcol);
void path_finder(int row, int col, int backrow, int backcol);
void drawline(int x1, int y1, int x2, int y2);
