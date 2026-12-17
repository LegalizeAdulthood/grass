#pragma once

/* texture.c */
void texture(int **grays, int rows, int columns);
float f1_asm(float **probabilities, int tones);
float f2_contrast(float **probabilities, int tones);
float f3_corr(float **probabilities, int tones);
float f4_var(float **probabilities, int tones);
float f5_idm(float **probabilities, int tones);
float f6_savg(float **probabilities, int tones);
float f7_svar(float **probabilities, int tones, double entropy);
float f8_sentropy(float **probabilities, int tones);
float f9_entropy(float **probabilities, int tones);
float f10_dvar(float **probabilities, int tones);
float f11_dentropy(float **probabilities, int tones);
float f12_icorr(float **probabilities, int tones);
float f13_icorr(float **probabilities, int tones);
float f14_maxcorr(float **probabilities, int tones);
float *vector(int first, int last);
float **matrix(int first_row, int last_row, int first_column, int last_column);
void results(const char *label, float *values);
void simplesrt(int count, float values[]);
void mkbalanced(float **values, int size);
void reduction(float **values, int size);
void hessenberg(float **values, int size, float real[], float imaginary[]);
