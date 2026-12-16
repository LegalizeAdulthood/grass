/* h_measure.cpp */

/****************************************************************************
 *
 * MODULE:       r.texture
 * AUTHOR(S):    Carmine Basco - basco@unisannio.it
 *               with hints from:
 * 			prof. Giulio Antoniol - antoniol@ieee.org
 * 			prof. Michele Ceccarelli - ceccarelli@unisannio.it

 * PURPOSE:      Intended to explain GRASS raster programming.
 *               Create map raster with textural features.
 *
 * COPYRIGHT:    (C) 2002 by University of Sannio (BN) - Italy
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 * Permission to use, copy, modify, and distribute this software and its
 * documentation for any purpose and without fee is hereby granted. This
 * software is provided "as is" without express or implied warranty.
 *
 *****************************************************************************/

float h_measure(int **gray_levels, int rows, int columns, int method, int distance);
float f1_asm(float **matrix, int tones);
float f2_contrast(float **matrix, int tones);
float f3_corr(float **matrix, int tones);
float f4_var(float **matrix, int tones);
float f5_idm(float **matrix, int tones);
float f6_savg(float **matrix, int tones);
float f7_svar(float **matrix, int tones, double entropy);
float f8_sentropy(float **matrix, int tones);
float f9_entropy(float **matrix, int tones);
float f10_dvar(float **matrix, int tones);
float f11_dentropy(float **matrix, int tones);
float f12_icorr(float **matrix, int tones);
float f13_icorr(float **matrix, int tones);
float f14_maxcorr(float **matrix, int tones);
float **matrix(int first_row, int last_row, int first_col, int last_col);
void simplesrt(int count, float values[]);
void mkbalanced(float **matrix, int tones);
void reduction(float **matrix, int tones);
void hessenberg(float **matrix, int tones, float real[], float imaginary[]);
