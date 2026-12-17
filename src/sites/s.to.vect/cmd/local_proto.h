#ifndef GRASS_SITES_VECTOR_HEADER_H
#define GRASS_SITES_VECTOR_HEADER_H

struct dig_head;

/* head_info.cpp */
int get_head_info(struct dig_head *head);
void set_default_head_info (struct dig_head *head);
/* new_screen.cpp */
int new_screen(void);

#endif
