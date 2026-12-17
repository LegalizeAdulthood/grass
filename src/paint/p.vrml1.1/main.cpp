#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
/* Written by Bill Brown, UIUC GMSL Laboratory
 */

#include <string.h>
#include <stdlib.h>
#include "pv.h"

struct Cell_head W;

int main(int argc, char *argv[])
{

    struct Option 	*rast_el, *rast_co, *out;
    struct Option       *exag_opt;
    char		*t_mapset;
    FILEDESC    	elevfd = 0, colorfd = 0;
    FILE                *vout = NULL;
    struct Colors       colr{};
    char 		errbuf[100];
    int                 shh, color_ok;
    double              exag, min, max;


    G_gisinit (argv[0]);
    shh = color_ok = 0;

    rast_el = G_define_option();
    rast_el->key            	= "elev";
    rast_el->type           	= TYPE_STRING;
    rast_el->required     	= YES;
    rast_el->gisprompt    	= "old,cell,raster";
    rast_el->description  	= "Name of elevation file.";

    rast_co = G_define_option();
    rast_co->key            	= "color";
    rast_co->type           	= TYPE_STRING;
    rast_co->required     	= NO;
    rast_co->gisprompt    	= "old,cell,raster";
    rast_co->description  	= "Name of color file.";

    exag_opt = G_define_option();
    exag_opt->key                    = "exag";
    exag_opt->type                   = TYPE_DOUBLE;
    exag_opt->required               = NO;
    char default_exaggeration[] = "1.0";
    exag_opt->answer                 = default_exaggeration;
    exag_opt->description            = "exaggeration";

    out = G_define_option();
    out->key                    = "output";
    out->type                   = TYPE_STRING;
    out->required               = YES;
    out->description            = "Name of new VRML file.";

    if (G_parser (argc, argv))
	exit (-1);

    G_get_set_window(&W);
    if (W.rows <= 0 || W.cols <= 0 || W.rows > std::numeric_limits<int>::max() / W.cols)
        G_fatal_error("The current region is too large for VRML coordinates");

    char any_mapset[] = "";
    t_mapset = G_find_cell2(rast_el->answer, any_mapset);
    if(!t_mapset){
	snprintf(errbuf, sizeof(errbuf),"Couldn't find raster file %s", rast_el->answer);
	G_fatal_error("%s", errbuf);
    }
    if ((elevfd = G_open_cell_old(rast_el->answer, t_mapset)) == -1)
    {
	G_fatal_error("Cannot open elevation raster [%s]", rast_el->answer);
    }

    {
    CELL cmin, cmax;
    struct Range range ;
    int is_fp;
    DCELL dmin, dmax;
    struct FPRange fp_range ;

	is_fp = G_raster_map_is_fp(rast_el->answer, t_mapset);
	if(is_fp){
	    if (G_read_fp_range(rast_el->answer, t_mapset, &fp_range) != 1 ) {
		snprintf(errbuf, sizeof(errbuf),
			"Range info for [%s] not available (run r.support)\n",
			rast_el->answer);
		G_fatal_error("%s", errbuf);
	    }
	    G_get_fp_range_min_max (&fp_range, &dmin, &dmax);
	    min = dmin;
	    max = dmax;
	}
	else{
	    if (G_read_range(rast_el->answer, t_mapset, &range) == -1) {
		snprintf(errbuf, sizeof(errbuf),
			"Range info for [%s] not available (run r.support)\n",
			rast_el->answer);
		G_fatal_error("%s", errbuf);
	    }
	    G_get_range_min_max (&range, &cmin, &cmax);
	    min = cmin;
	    max = cmax;
	}
    }

    if(rast_co->answer){
	t_mapset = NULL;
	t_mapset = G_find_cell2(rast_co->answer, any_mapset);
	if(!t_mapset){
	    snprintf(errbuf, sizeof(errbuf),"Couldn't find raster file %s", rast_co->answer);
	    G_warning("%s", errbuf);
	}
	else if ((colorfd = G_open_cell_old(rast_co->answer, t_mapset)) == -1)
	{
	    snprintf(errbuf, sizeof(errbuf),"Not able to open cellfile for [%s]",
                    rast_co->answer);
	    G_warning("%s", errbuf);
	}
	else{
            color_ok = G_read_colors(rast_co->answer, t_mapset, &colr) >= 0;
            if (!color_ok)
                G_close_cell(colorfd);
	}
    }

    /* TODO: if file exists, just append new objects */
    /* Append the standard suffix if the output does not have it yet. */
    std::string outfile = out->answer;
    if (outfile.size() < 4 || outfile.compare(outfile.size() - 4, 4, ".wrl") != 0)
        outfile += ".wrl";
    fprintf(stderr, "Opening %s for writing...\n", outfile.c_str());
    vout = fopen(outfile.c_str(), "w");
    if (!vout)
        G_fatal_error("Cannot open VRML output file [%s]", outfile.c_str());

    exag = 1.0;
    if(exag_opt->answer){
	sscanf(exag_opt->answer,"%lf", &exag);
    }

    if (!std::isfinite(exag) || exag < 0)
        G_fatal_error("Invalid elevation exaggeration");
    if (!std::isfinite(min) || !std::isfinite(max))
        min = max = 0;
    init_coordcnv(exag, &W, min, max);

    vrml_begin(vout);
/*
    vrml_put_view(vout, NULL);
*/
    vrml_put_grid(vout, &W, elevfd, colorfd, &colr, color_ok,
		  W.rows, W.cols, shh);
    vrml_end(vout);


    G_close_cell(elevfd);
    if (color_ok)
    {
        G_close_cell(colorfd);
        G_free_colors(&colr);
    }
    const bool failed = ferror(vout) != 0;
    const int closed = fclose(vout);
    if (failed || closed != 0)
        G_fatal_error("Cannot finish VRML output file [%s]", outfile.c_str());
    return 0;

}


static double scaleXZ, scaleY;
static double transX, transY, transZ;
static double Xrange,Yrange,Zrange;


/* REMEMBER -
 * Y is HEIGHT
 * Z is northing-W.south
 * X is adjusted easting-W.west
*/

/*
 * This could be entered as a vrml scale to preserve real
 * geographic coords, but I'm not sure how good the average
 * vrml viewer is at setting appropriate z-depths, so testing
 * first like this.
*/

/* TODO:
 * change scale & use G_distance for latlon to preserve meter units
*/

int
init_coordcnv(double exag, struct Cell_head *w, double min, double max)
{

    Yrange = (max-min) * exag;
    Zrange = (w->rows-1) * w->ns_res;
    Xrange = (w->cols-1) * w->ew_res;

    transX = -(G_col_to_easting (0.5, w));
    transZ = -(G_row_to_northing (0.5, w));
    transY = -min;

    const double extent = std::max({Xrange, Yrange, Zrange});
    scaleXZ = extent > 0 ? 1.0 / extent : 1.0;
    scaleY = exag * scaleXZ;

   return 0;
}

int
do_coordcnv(double *dval, int axis)
{
double dret = 0.0;

    switch (axis){
	case 'x':
	case 'X':
	    dret = (*dval + transX) * scaleXZ;
	    break;
	case 'z':
	case 'Z':
	    dret = (Zrange - (*dval + transZ)) * scaleXZ;
	    break;
	case 'y':
	case 'Y':
	    dret = (*dval + transY) * scaleY;
	    break;
	default:
	    G_fatal_error("invalid axis: %c", axis);
	    break;
    }

    *dval = dret;
    return 0;
}

