#pragma once

#include "gprojects.h"

struct ScsCoordinate {
    double x;
    double y;
};

class ScsExportProjection {
public:
    explicit ScsExportProjection(struct Key_Value *projection);
    ~ScsExportProjection();

    ScsExportProjection(const ScsExportProjection &) = delete;
    ScsExportProjection &operator=(const ScsExportProjection &) = delete;

    /* Convert projected coordinates into longitude and latitude in degrees. */
    ScsCoordinate geographic(double x, double y);

private:
    struct pj_info input_ = {};
    struct pj_info geographic_ = {};
};
