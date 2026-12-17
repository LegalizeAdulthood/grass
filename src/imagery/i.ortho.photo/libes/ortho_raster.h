#ifndef GRASS_ORTHOPHOTO_RASTER_H
#define GRASS_ORTHOPHOTO_RASTER_H

#include "orthophoto.h"
#include "rectification.h"

double active_mean_elevation(const Ortho_Control_Points &points);
void ortho_window(Cell_head &window, const Cell_head &reference,
                  Ortho_Image_Group &group, double mean_elevation);
void ortho_rasters(TargetLocation &target, Ortho_Image_Group &group,
                   const std::vector<RectificationOutput> &outputs,
                   char *elevation, char *elevation_mapset);

#endif
