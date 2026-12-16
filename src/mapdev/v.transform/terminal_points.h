#pragma once

#include <array>

#include "control_points.h"

using RegistrationRow = std::array<std::array<char, 32>, 4>;
using RegistrationForm = std::array<RegistrationRow, maximum_control_points>;

enum class RegistrationStatus { accepted, invalid, canceled };

RegistrationStatus ask_transform_coor(RegistrationForm &form, std::vector<ControlPoint> &points);
bool create_transform_from_user();
