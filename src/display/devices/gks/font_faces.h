#ifndef GRASS_GKS_FONT_FACES_H
#define GRASS_GKS_FONT_FACES_H

#include <string_view>
#include <gks/gks.h>
#include <gks/hershey_fonts.h>

struct GrassGksFont
{
    std::string_view name;
    Gint font;
};

inline constexpr GrassGksFont gks_font_faces[] = {
    {"gothgbt", GTXF_HERSHEY_GOTHICENG}, {"gothgrt", GTXF_HERSHEY_GOTHICGER},
    {"gothitt", GTXF_HERSHEY_GOTHICITA}, {"italicc", GTXF_HERSHEY_TIMESI},
    {"italiccs", GTXF_HERSHEY_TIMESI}, {"italict", GTXF_HERSHEY_TIMESIB},
    {"romanc", GTXF_HERSHEY_TIMESR}, {"romancs", GTXF_HERSHEY_ROWMANS},
    {"romand", GTXF_HERSHEY_ROWMAND}, {"romanp", GTXF_HERSHEY_FUTURAL},
    {"romans", GTXF_HERSHEY_ROWMANS}, {"romant", GTXF_HERSHEY_ROWMANT},
    {"scriptc", GTXF_HERSHEY_SCRIPTC}, {"scripts", GTXF_HERSHEY_SCRIPTS}
};

#endif
