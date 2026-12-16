#pragma once

#include <string>

#include "Vect.h"
#include "export_projection.h"

struct GefHeader {
    char map_name[50];
    long orig_scale;
    char area_name[33];
    char organization[33];
    char source_date[12];
    char data_type[18];
    int zone;
};

bool get_head_info(const struct dig_head &vector, GefHeader &header);
void write_gef_head(const struct Map_info &map, const GefHeader &header,
                    struct Key_Value *keys, ScsExportProjection &projection, FILE *output);
void write_gef_lines(struct Map_info &map, struct line_pnts *points,
                     struct Categories *cats, ScsExportProjection &projection, FILE *output);
void write_gef_points(struct Map_info &map, struct line_pnts *points,
                      struct Categories *cats, ScsExportProjection &projection, FILE *output);
void write_gef_featrs(struct Map_info &map, struct line_pnts *points,
                      struct Categories *cats, ScsExportProjection &projection, FILE *output);
void write_gef_coordinates(const struct line_pnts *points,
                           ScsExportProjection &projection, FILE *output);
std::string gef_label(struct Categories *cats, int category);
