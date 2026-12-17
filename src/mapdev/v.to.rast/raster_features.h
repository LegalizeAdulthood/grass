#ifndef GRASS_VECTOR_RASTER_FEATURES_H
#define GRASS_VECTOR_RASTER_FEATURES_H

#include "gis.h"
#include "Vect.h"

#include <vector>

class RasterPage;

class VectorRasterFeatures
{
public:
    explicit VectorRasterFeatures(Map_info &map);

    CELL minimum_category() const { return minimum_; }
    CELL maximum_category() const { return maximum_; }
    void draw(RasterPage &page) const;

private:
    struct Feature
    {
        int index;
        CELL category;
    };
    struct Area
    {
        Feature feature;
        double size;
    };

    Map_info &map_;
    std::vector<Area> areas_;
    std::vector<Feature> lines_;
    std::vector<Feature> points_;
    CELL minimum_ = 0;
    CELL maximum_ = 0;
};

#endif
