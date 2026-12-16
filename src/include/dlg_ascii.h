#pragma once

#include <cstdio>

int dlg_read_ascii_indices(FILE *stream, int count, int *indices);
int dlg_write_ascii_index(FILE *stream, int value);
