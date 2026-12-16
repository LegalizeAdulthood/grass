#include <cmath>
#include "gis.h"
#include "transects.h"

constexpr double pi = 3.14159265358979323846;

double
dcos (double x)
{
	return std::cos(x * pi / 180.0);
}

double
dsin (double x)
{
	return std::sin(x * pi / 180.0);
}
