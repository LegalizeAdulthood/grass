/*
 * $Id$
 *
 * Copyright (C) 2000 by the GRASS Development Team
 * Author: Bob Covill <bcovill@tekmap.ns.ca>
 *
 * This Program is free software under the GPL (>=v2)
 * Read the file COPYING coming with GRASS for details
 *
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmath>
#include "gis.h"
#include "local_proto.h"

#ifdef GRASS_PROFILE_MONITOR
#include "display.h"
#include "raster.h"

static int move(int x, int y);
static int cont(int x, int y);
static int min_range[5], max_range[5];
static int which_range;
static int change_range;
#endif
static double dist, e = 0, n = 0;

int main(int argc, char *argv[])
{
    char *name, *outfile, *mapset, msg[256];
    int fd, projection;
    FILE *fp;
    double res;
    char errbuf[256], *null_string;
    int coords = 0, i, k = -1;
    double e1, e2, n1, n2;
    RASTER_MAP_TYPE data_type;
    struct Cell_head window;
    struct
    {
	struct Option *opt1, *profile, *res, *output, *null_str;
	struct Flag *i, *g;
    }
    parm;
    struct GModule *module;

    G_gisinit(argv[0]);

    /* Set description */
    module = G_define_module();
    module->description = ""
	"Outputs the raster map layer values lying on user-defined line(s).";

    parm.opt1 = G_define_option();
    parm.opt1->key = "input";
    parm.opt1->type = TYPE_STRING;
    parm.opt1->required = YES;
    parm.opt1->multiple = NO;
    parm.opt1->gisprompt = "old,cell,raster";
    parm.opt1->description = "Name of existing raster map";

    parm.output = G_define_option();
    parm.output->key = "output";
    parm.output->type = TYPE_STRING;
    parm.output->required = NO;
    char default_output[] = "-";
    parm.output->answer     = default_output;
    parm.output->gisprompt = "old,cell,raster";
    parm.output->description = "Name of file for output (use output=- for stdout)";

    parm.profile = G_define_option();
    parm.profile->key = "profile";
    parm.profile->type = TYPE_STRING;
    parm.profile->required = NO;
    parm.profile->multiple = YES;
    parm.profile->key_desc = "east,north";
    parm.profile->description = "Profile Coordinate Pairs";

    parm.res = G_define_option();
    parm.res->key = "res";
    parm.res->type = TYPE_DOUBLE;
    parm.res->required = NO;
    parm.res->description =
	"Resolution along profile (default = current region resolution)";

    parm.null_str = G_define_option() ;
    parm.null_str->key        = "null";
    parm.null_str->type       = TYPE_STRING;
    parm.null_str->required   = NO;
    char default_null[] = "*";
    parm.null_str->answer     = default_null;
    parm.null_str->description= "Char string to represent no data cell" ;

    parm.i = G_define_flag();
    parm.i->key = 'i';
    parm.i->description = "Interactively select End-Points";

    parm.g = G_define_flag();
    parm.g->key = 'g';
    parm.g->description =
	"Output easting and northing in first two columns of four column output";


    if (G_parser(argc, argv))
	exit(1);

    if ((!parm.i->answer) && (!parm.profile->answer)) {
	snprintf(msg, sizeof(msg), "Either -i flag and/or profile parameter must be used.");
	G_fatal_error("%s", msg);
    }

#ifndef GRASS_PROFILE_MONITOR
    if (parm.i->answer)
        G_fatal_error("Interactive profiles require a graphics monitor build");
#endif

    null_string = parm.null_str->answer;

    G_get_window(&window);
    projection = G_projection();
    if (parm.res->answer) {
	res = atof(parm.res->answer);
	/* Catch bad resolution ? */
	if (!std::isfinite(res) || res <= 0) {
	    snprintf(msg, sizeof(msg), "ILLEGAL Resolution!\n");
	    G_fatal_error("%s", msg);
	}
    }
    else {
	/* Do average of EW and NS res */
	res = (window.ew_res + window.ns_res) / 2;
    }

    fprintf(stderr, "Using Resolution %f\n", res);

    G_begin_distance_calculations();

    /* Open Input File for reading */
    /* Get Input Name */
    name = parm.opt1->answer;
    if (parm.g->answer)
	coords = 1;

    /* Open Raster File */
    char any_mapset[] = "";
    if (NULL == (mapset = G_find_cell2(name, any_mapset))) {
	snprintf(msg, sizeof(msg), "Cannot find mapset for %s \n", name);
	G_fatal_error("%s", msg);
    }
    if (0 > (fd = G_open_cell_old(name, mapset))) {
	snprintf(msg, sizeof(msg), "Cannot open File %s\n", name);
	G_fatal_error("%s", msg);
    }

    /* Open ASCII file for output or stdout */
    outfile = parm.output->answer;

    if ((strcmp("-", outfile)) == 0) {
	fp = stdout;
    }
    else if (NULL == (fp = fopen(outfile, "w"))) {
	snprintf(errbuf, sizeof(errbuf), "Not able to open file for [%s]", outfile);
	G_fatal_error("%s", errbuf);
    }

    /* Get Raster Type */
    data_type = G_raster_map_type(name, mapset);
    /* Done with file */

    /* Get coords */
#ifdef GRASS_PROFILE_MONITOR
    if (parm.i->answer) {
	if (R_open_driver() != 0)
	    G_fatal_error("Unable to open the graphics monitor");
	D_setup(0);

	G_setup_plot(D_get_d_north(),
		     D_get_d_south(),
		     D_get_d_west(), D_get_d_east(), move, cont);
    }
#endif

    /* Show message giving output format */
    fprintf(stderr, "Output Format:\n");
    if (coords == 1) {
	fprintf(stderr,
		"[Easting] [Northing] [Along Track Dist.(m)] [Elevation]\n\n");
    }
    else {
	fprintf(stderr, "[Along Track Dist.(m)] [Elevation]\n\n");
    }

    /* Get Profile Start Coords */
#ifdef GRASS_PROFILE_MONITOR
    if (parm.i->answer) {
	/* Select points interactively */
	int screen_x = (D_get_d_west() + D_get_d_east()) / 2;
	int screen_y = (D_get_d_north() + D_get_d_south()) / 2;
	int button;

	dist = 0;

	fprintf(stderr, "\n\n");
	fprintf(stderr, "Use mouse to select Start Point\n");
	R_get_location_with_pointer(&screen_x, &screen_y, &button);
	e1 = D_d_to_u_col((double)screen_x);
	n1 = D_d_to_u_row((double)screen_y);

	fprintf(stderr, "\nUse mouse to draw profile line\n");
	fprintf(stderr, "Buttons:\n");
	fprintf(stderr, "Left:   Mark next point\n");
	fprintf(stderr, "Middle: Mark next point\n");
	fprintf(stderr, "Right:  Finish profile and exit\n\n");

	while (button != 3) {
	    R_get_location_with_pointer(&screen_x, &screen_y, &button);
	    if (button == 1 || button == 2) {
		e2 = D_d_to_u_col((double)screen_x);
		n2 = D_d_to_u_row((double)screen_y);
	    }
	    else {
		break;
	    }

	    /* draw line from p1 to p2 */
	    G_plot_line(e1, n1, e2, n2);

	    /* Get profile info */
	    do_profile(e1, e2, n1, n2, name, coords, res, fd, data_type, fp, null_string);

	    n1 = n2;
	    e1 = e2;
	    R_stabilize();
	}

	R_close_driver();
    }
    else
#endif
    {
	/* Coords from Command Line */
	for (i = 0; parm.profile->answers[i]; i += 2) {
	    /* Test for number coordinate pairs */
	    k = i;
	}

	if (k == 0) {
	    /* Only one coordinate pair supplied */
	    if (!G_scan_easting(parm.profile->answers[0], &e1, projection))
		    G_fatal_error("Invalid easting <%s>", parm.profile->answers[0]);
	    if (!G_scan_northing(parm.profile->answers[1], &n1, projection))
		    G_fatal_error("Invalid northing <%s>", parm.profile->answers[1]);
	    e2 = e1;
	    n2 = n1;
	    /* Get profile info */
	    do_profile(e1, e2, n1, n2, name, coords, res, fd, data_type, fp, null_string);
	}
	else {
	    for (i = 0; i <= k - 2; i += 2) {
		if (!G_scan_easting(parm.profile->answers[i], &e1, projection))
		    G_fatal_error("Invalid easting <%s>", parm.profile->answers[i]);
		if (!G_scan_northing(parm.profile->answers[i + 1], &n1, projection))
		    G_fatal_error("Invalid northing <%s>", parm.profile->answers[i + 1]);
		if (!G_scan_easting(parm.profile->answers[i + 2], &e2, projection))
		    G_fatal_error("Invalid easting <%s>", parm.profile->answers[i + 2]);
		if (!G_scan_northing(parm.profile->answers[i + 3], &n2, projection))
		    G_fatal_error("Invalid northing <%s>", parm.profile->answers[i + 3]);
		/* Get profile info */
		do_profile(e1, e2, n1, n2, name, coords, res, fd, data_type,
			   fp, null_string);

	    }
	}
    }

    G_close_cell(fd);
    if ((fp == stdout ? fflush(fp) : fclose(fp)) != 0)
        G_fatal_error("Unable to write profile output");

    return 0;
}				/* Done with main */

/* Calculate the Profile Now */
/* Establish parameters */
int do_profile(double e1, double e2, double n1, double n2, char *name, int coords,
		double res, int fd, RASTER_MAP_TYPE data_type, FILE * fp, char *null_string)
{
    float rows, cols, LEN;
    double Y, X, AZI;

    cols = e1 - e2;
    rows = n1 - n2;

    LEN = G_distance(e1, n1, e2, n2);
    fprintf(stderr, "Approx. transect length %f m.\n", LEN);

    /* Calculate Azimuth of Line */
    if (rows == 0 && cols == 0) {
	/* Special case for no movement */
	e = e1;
	n = n1;
	read_rast(e, n, dist, fd, coords, data_type, fp, null_string);
    }

    if (rows >= 0 && cols < 0) {
	/* SE Quad or due east */
	AZI = atan((rows / cols));
	Y = res * sin(AZI);
	X = res * cos(AZI);
	if (Y < 0)
	    Y = Y * -1.;
	if (X < 0)
	    X = X * -1.;
	if (e != 0.0 && (e != e1 || n != n1)) {
	    dist -= G_distance(e, n, e1, n1);
	}
	for (e = e1, n = n1; e < e2 || n > n2; e += X, n -= Y) {
	    read_rast(e, n, dist, fd, coords, data_type, fp, null_string);
	    /* d+=res; */
	    dist += G_distance(e - X, n + Y, e, n);
	}
    }

    if (rows < 0 && cols <= 0) {
	/* NE Quad  or due north */
	AZI = atan((cols / rows));
	X = res * sin(AZI);
	Y = res * cos(AZI);
	if (Y < 0)
	    Y = Y * -1.;
	if (X < 0)
	    X = X * -1.;
	if (e != 0.0 && (e != e1 || n != n1)) {
	    dist -= G_distance(e, n, e1, n1);
	    /*
	     * read_rast (e1, n1, dist, fd, coords, data_type, fp, null_string);
	     */
	}
	for (e = e1, n = n1; e < e2 || n < n2; e += X, n += Y) {
	    read_rast(e, n, dist, fd, coords, data_type, fp, null_string);
	    /* d+=res; */
	    dist += G_distance(e - X, n - Y, e, n);
	}
    }

    if (rows > 0 && cols >= 0) {
	/* SW Quad or due south */
	AZI = atan((rows / cols));
	X = res * cos(AZI);
	Y = res * sin(AZI);
	if (Y < 0)
	    Y = Y * -1.;
	if (X < 0)
	    X = X * -1.;
	if (e != 0.0 && (e != e1 || n != n1)) {
	    dist -= G_distance(e, n, e1, n1);
	}
	for (e = e1, n = n1; e > e2 || n > n2; e -= X, n -= Y) {
	    read_rast(e, n, dist, fd, coords, data_type, fp, null_string);
	    /* d+=res; */
	    dist += G_distance(e + X, n + Y, e, n);
	}
    }

    if (rows <= 0 && cols > 0) {
	/* NW Quad  or due west */
	AZI = atan((rows / cols));
	X = res * cos(AZI);
	Y = res * sin(AZI);
	if (Y < 0)
	    Y = Y * -1.;
	if (X < 0)
	    X = X * -1.;
	if (e != 0.0 && (e != e1 || n != n1)) {
	    dist -= G_distance(e, n, e1, n1);
	}
	for (e = e1, n = n1; e > e2 || n < n2; e -= X, n += Y) {
	    read_rast(e, n, dist, fd, coords, data_type, fp, null_string);
	    /* d+=res; */
	    dist += G_distance(e + X, n - Y, e, n);
	}
    }
    /*
     * return dist;
     */
    return 0;
}				/* done with do_profile */

#ifdef GRASS_PROFILE_MONITOR
static int move(int x, int y)
{
    D_move_abs(x, y);

    return 0;
}

static int cont(int x, int y)
{
    if (D_cont_abs(x, y)) {	/* clipped */
	change_range = 1;
    }
    else {			/* keep track of left,right x for lines drawn in window */

	if (change_range) {
	    which_range++;
	    min_range[which_range] = max_range[which_range] = x;
	    change_range = 0;
	}
	else {
	    if (x < min_range[which_range])
		min_range[which_range] = x;
	    else if (x > max_range[which_range])
		max_range[which_range] = x;
	}
    }

    return 0;
}

#endif
