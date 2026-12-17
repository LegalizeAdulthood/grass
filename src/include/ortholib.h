#ifndef GRASS_ORTHOLIB_H
#define GRASS_ORTHOLIB_H

#include <stdio.h>

/* from imagery/libes */
/* ask_camera.cpp */
int I_ask_camera_old(const char *prompt, char *camera);
int I_ask_camera_new(const char *prompt, char *camera);
int I_ask_camera_any(const char *prompt, char *camera);
/* cam.cpp */
FILE *I_fopen_group_camera_new(char *group);
FILE *I_fopen_group_camera_old(char *group);
/* camera.cpp */
int I_put_group_camera(char *group, char *camera);
int I_get_group_camera(char *group, char *camera);
/* elev.cpp */
int I_put_group_elev(char *group, char *raster, char *mapset, char *location,
                     char *expression, char *units, char *null_value);
int I_get_group_elev(char *group, char *raster, char *mapset, char *location,
                     char *expression, char *units, char *null_value);
/* find_camera.cpp */
int I_find_camera(char *camera);
int I_find_camera_file(char *camera, char *file);
/* find_init.cpp */
int I_find_initial(char *group);
/* fopen_camera.cpp */
FILE *I_fopen_cam_file_new(char *camera);
FILE *I_fopen_cam_file_append(char *camera);
FILE *I_fopen_cam_file_old(char *camera);
int I_georef(double, double, double *, double *, double [3], double [3]);
/* group_elev.cpp */
FILE *I_fopen_group_elev_new(char *group);
FILE *I_fopen_group_elev_old(char *group);
int I_find_group_elev_file(char *group);
/* init.cpp */
FILE *I_fopen_group_init_new(char *group);
FILE *I_fopen_group_init_old(char *group);
/* initial.c */
int I_get_camera(char *);
int I_put_camera(char *);
/* ls_cameras.cpp */
int I_list_cameras(int full);
/* ls_elev.cpp */
int I_list_elev(int full);
/* open_camera.cpp */
int I_open_cam_file_new(char *camera, char *file);
int I_open_cam_file_old(char *camera, char *file);
/* title_camera.cpp */
int I_get_cam_title(char *camera, char *title, int length);
int I_put_camera_title(char *camera, char *title);
/* vask_block.c */
int I_vask_block_new(char **, char *, char *);
int I_vask_block_old(char **, char *, char *);
int I_vask_subblock_new(char **, char *, char *, int, char *);

#endif
