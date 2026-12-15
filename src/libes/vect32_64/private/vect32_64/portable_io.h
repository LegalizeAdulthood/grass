#ifndef GRASS_VECT32_64_PORTABLE_IO_H
#define GRASS_VECT32_64_PORTABLE_IO_H

#include <vect/digit.h>

#ifdef __cplusplus
extern "C" {
#endif

char *dig_convert_buffer(int n);
int dig_internal_del_area(struct Map_info *map, int area);
double *dig_double_convert(double *input, double *output, int count, struct dig_head *head);
int dig_fill_head_portable(struct dig_head *h);
float *dig_float_convert(float *input, float *output, int count, struct dig_head *head);
int dig_fread_port_C(char *buffer, int count, FILE *stream);
int dig_fread_port_D(double *buffer, int count, FILE *stream);
int dig_fread_port_F(float *buffer, int count, FILE *stream);
int dig_fread_port_P(plus_t *buffer, int count, FILE *stream);
int dig_fread_port_S(short *buffer, int count, FILE *stream);
int dig_fwrite_port_C(char *buffer, int count, FILE *stream);
int dig_fwrite_port_D(double *buffer, int count, FILE *stream);
int dig_fwrite_port_F(float *buffer, int count, FILE *stream);
int dig_fwrite_port_I(int *buffer, int count, FILE *stream);
int dig_fwrite_port_L(long *buffer, int count, FILE *stream);
int dig_fwrite_port_P(plus_t *buffer, int count, FILE *stream);
int dig_fwrite_port_S(short *buffer, int count, FILE *stream);
struct dig_head *dig_get_cur_in_head (void);
struct dig_head *dig_get_cur_out_head (void);
struct dig_head *dig_get_default_in_head (void);
struct dig_head *dig_get_default_out_head (void);
struct dig_head *dig_get_default_port_head (void);
struct dig_head *dig_internal_get_head (void);
int dig_Init_portable_code(int p);
long *dig_int_convert(int *input, long *output, int count, struct dig_head *head);
int *dig_long_convert_to_int(long *input, int *output, int count, struct dig_head *head);
plus_t *dig_long_convert_to_plus_t(long *input, plus_t *output, int count, struct dig_head *head);
long *dig_plus_t_convert(plus_t *input, long *output, int count, struct dig_head *head);
int dig_set_cur_out_head(struct dig_head *h);

#ifdef __cplusplus
}
#endif

#endif
