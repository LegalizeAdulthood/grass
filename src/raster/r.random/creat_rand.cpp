#include <random>
#include "gis.h"
#include "local_proto.h"

static std::mt19937 engine;

long make_rand(long count)
{
    return std::uniform_int_distribution<long>(0, count - 1)(engine);
}

void init_rand()
{
    std::random_device source;
    engine.seed(source());
}

/* vim: set softtabstop=4 shiftwidth=4 expandtab: */
