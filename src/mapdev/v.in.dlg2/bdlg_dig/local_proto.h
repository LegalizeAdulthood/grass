#pragma once

struct Map_info;
struct dlg;
struct dig_head;
struct line_pnts;

void hd_dlg_to_dig(struct dlg *input, struct dig_head *output);
void dig_write_line(Map_info *map, line_pnts *points, double *x, double *y,
                    int coordinate_count, int type);
void dig_write_point(Map_info *map, line_pnts *points, double *x, double *y,
                     int type);
int breakout_xy(double *coordinates, int coordinate_count, double **x,
                double **y);
