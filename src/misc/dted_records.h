#pragma once

constexpr int dted_record_capacity = 8 + 9999 * 2 + 4 + 1;

int read_dted_record(int fd, char *buffer, int capacity, int &profile_size);
