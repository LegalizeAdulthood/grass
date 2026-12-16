#pragma once

#include "Vect.h"
#include "line_coords.h"

plus_t walk_back(struct Map_info *map, plus_t start_line);
plus_t walk_forward_and_pick_up_coords(struct Map_info *map, plus_t start_line,
                                       struct line_pnts *points, struct line_coords *coords,
                                       plus_t *lines_visited, char *ascii_line_type);
