#ifndef GRASS_R_SUPPORT_INTER_PROTO_H
#define GRASS_R_SUPPORT_INTER_PROTO_H

#include <cstdint>
#include "gis.h"

/* ask_format.cpp */
int ask_format(char *name, struct Cell_head *header, std::int64_t filesize);
/* check_new.cpp */
int check_new_compressed(struct Cell_head *header, int fd);
/* check_old.cpp */
int check_old_compressed(struct Cell_head *header, int fd);
/* check_un.cpp */
bool matches_size(const struct Cell_head &header, int bytes, std::int64_t size);
int check_uncompressed(struct Cell_head *header, std::int64_t filesize,
                       RASTER_MAP_TYPE type);
/* factors.cpp */
int factors(FILE *stream, std::int64_t size, int bytes);
/* hitreturn.cpp */
int hitreturn(void);
/* row_addr.cpp */
int next_row_addr(int fd, std::int64_t *offset, int width);

/* Legacy terminal menu declarations. */
int check_stats(char *name);
int do_histogram(char *name, char *mapset);

#endif
