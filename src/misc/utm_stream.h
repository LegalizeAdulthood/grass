#pragma once

enum class UtmDirection { from_geographic, to_geographic };
int run_utm(int argc, char **argv, UtmDirection direction);
