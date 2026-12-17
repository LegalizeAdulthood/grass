/***************************************************************************/
/***************************************************************************/
/*
    CRS.H - Center for Remote Sensing rectification routines

    Written By: Brian J. Buckley

            At: The Center for Remote Sensing
                Michigan State University
                302 Berkey Hall
                East Lansing, MI  48824
                (517)353-7195

    Written: 12/19/91

    Last Update: 12/26/91 Brian J. Buckley
*/
/***************************************************************************/
/***************************************************************************/

#ifndef GRASS_RECTIFY_CRS_H
#define GRASS_RECTIFY_CRS_H

struct Control_Points;

#define MAXORDER 3

void CRS_georef2(int count, double east[], double north[], double east_coefficients[],
                 double north_coefficients[], int order);
int CRS_georef(double east, double north, double *result_east, double *result_north,
               double east_coefficients[], double north_coefficients[], int order);
int CRS_compute_georef_equations(Control_Points *points, double forward_east[],
                                 double forward_north[], double inverse_east[],
                                 double inverse_north[], int order);

#endif
