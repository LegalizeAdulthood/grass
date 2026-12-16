#pragma once

#include <string>

#include "gprojects.h"

class SourceVectorEnvironment
{
public:
    SourceVectorEnvironment(const std::string &database, const std::string &location,
                            const std::string &mapset);
    ~SourceVectorEnvironment();

    SourceVectorEnvironment(const SourceVectorEnvironment &) = delete;
    SourceVectorEnvironment &operator=(const SourceVectorEnvironment &) = delete;
};

class VectorProjection
{
public:
    explicit VectorProjection(const char *role);
    ~VectorProjection();

    VectorProjection(const VectorProjection &) = delete;
    VectorProjection &operator=(const VectorProjection &) = delete;

    bool project_to(VectorProjection &destination, double &x, double &y);
    void print_parameters(VectorProjection &destination);
    int zone() const;

private:
    pj_info parameters = {};
};
