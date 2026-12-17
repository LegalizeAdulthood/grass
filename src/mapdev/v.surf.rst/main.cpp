/*-
 * Written by H. Mitasova, I. Kosinovsky, D. Gerdes Fall 1993
 * University of Illinois
 * US Army Construction Engineering Research Lab
 * Copyright 1993, H. Mitasova (University of Illinois),
 * I. Kosinovsky, (USA-CERL), and D.Gerdes (USA-CERL)
 *
 *This program is free software; you can redistribute it and/or
 *modify it under the terms of the GNU General Public License
 *as published by the Free Software Foundation; either version 2
 *of the License, or (at your option) any later version.
 *
 *This program is distributed in the hope that it will be useful,
 *but WITHOUT ANY WARRANTY; without even the implied warranty of
 *MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *GNU General Public License for more details.
 *
 *You should have received a copy of the GNU General Public License
 *along with this program; if not, write to the Free Software
 *Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA
 *
 * modified by McCauley in August 1995
 * modified by Mitasova in August 1995
 * modified by Mitasova in November 1999 (dmax, timestamp update,
 * dnorm independent tension - -t flag
 */

#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "raster_scratch.h"
#include "Vect.h"

#include "gis.h"
#include "site.h"
#include "linkm.h"
#include "bitmap.h"
#include "interpf.h"

#include "tree.h"
#include "surf.h"
#include "dataquad.h"


#define SCIK1 1 /*100000*/
#define SCIK2 1 /*100000*/
#define SCIK3 1 /*100000*/

double /* pargr */ ns_res, ew_res;
double dmin, dmax;
int KMAX2, KMIN, KMAX, totsegm, deriv, dtens;
struct Map_info Map;
struct Categories cats;

struct interp_params params;
struct tree_info *info;

double *az = NULL, *adx = NULL, *ady = NULL, *adxx = NULL, *adyy = NULL,
*adxy = NULL;
double /* error */ ertot, ertre, zminac, zmaxac, zmult;
struct multtree *root;

int total = 0;
int NPOINT = 0;
int OUTRANGE = 0;
int NPT = 0;

double DETERM;
int NERROR, cond1, cond2;
char fncdsm[32];
char filnam[10];

char *treefile = NULL;
char *overfile = NULL;

FILE *fdinp, *fdredinp, *fdzout, *fddxout, *fddyout, *fdxxout, *fdyyout,
*fd4, *fxyout, *fddevi = NULL;

char *input;
char *mapset = NULL;
char *mapset1 = NULL;
char *elev = NULL;
char *slope = NULL;
char *aspect = NULL;
char *pcurv = NULL;
char *tcurv = NULL;
char *mcurv = NULL;
char *maskmap = NULL;
char *redinp = NULL;
char *devi = NULL;
std::size_t sdisk, disk, ddisk, sddisk;

double gmin, gmax, c1min, c1max, c2min, c2max, fi, rsm;
double xmin, xmax, ymin, ymax, zmin, zmax;
double theta, scalex;

struct BM *bitmask;
struct Cell_head cellhd;

char msg[1024];


static void write_tree_map(char *name, const char *description,
                           double x_origin, double y_origin)
{
  Map_info map{};
  if (Vect_open_new(&map, name) < 1)
    clean_fatal_error("Unable to open the output spline tree vector");
  std::unique_ptr<Map_info, decltype(&Vect_close)> output(&map, Vect_close);

  map.head.W = cellhd.west;
  map.head.E = cellhd.east;
  map.head.N = cellhd.north;
  map.head.S = cellhd.south;
  G_strncpy(map.head.your_name, "grass", sizeof(map.head.your_name) - 1);
  snprintf(map.head.map_name, sizeof(map.head.map_name), "%s for %s", description, input);
  map.head.orig_scale = 100000;
  map.head.plani_zone = G_zone();
  print_tree(root, x_origin, y_origin, &map);
  if (Vect_close(output.release()) != 0)
    clean_fatal_error("Unable to close the output spline tree vector");
}

static int interpolate (int argc, char *argv[])
{
  std::unique_ptr<FILE, decltype(&fclose)> deviations(nullptr, fclose);
  int per, npmin;
  int ii, i, n_rows, n_cols;
  double x_orig, y_orig, dnorm, deltx, delty, xm, ym;
  char dmaxchar[200];
  char dminchar[200];
  Site_head inhead, devihead;
  struct quaddata *data;
  struct multfunc *functions;
  struct multtree *tree;
  int open_check;

  struct GModule *module;
  struct
  {
    struct Option *input, *elev, *slope, *aspect, *pcurv, *tcurv, *mcurv, *treefile,
    *overfile, *maskmap, *dmin, *dmax, *zmult, *fi, *rsm, *segmax, *npmin,
    *devi,*theta, *scalex;
  } parm;
  struct
  {
    struct Flag *deriv, *cat, *iselev, *cprght;
  } flag;


  G_gisinit (argv[0]);

  module = G_define_module();
  module->description =
	"Interpolation and topographic analysis from given "
	"contour data in vector format to GRASS floating point "
	"raster format using regularized spline with tension.";

  if (G_get_set_window (&cellhd) == -1)
    exit (0);
  ew_res = cellhd.ew_res;
  ns_res = cellhd.ns_res;
  n_cols = cellhd.cols;
  n_rows = cellhd.rows;
  x_orig = cellhd.west;
  y_orig = cellhd.south;
  xm = cellhd.east;
  ym = cellhd.north;
  if (ew_res < ns_res)
    dmin = ew_res / 2;
  else
    dmin = ns_res / 2;
  disk = static_cast<std::size_t>(n_rows) * n_cols * sizeof(FCELL);
  sdisk = disk;
  sprintf (dmaxchar, "%f", dmin * 5);
  sprintf (dminchar, "%f", dmin);

    fprintf (stderr, "\n");
/*    fprintf (stderr, "\n");
    fprintf (stderr, "Version: GRASS5.0 beta,  update: Novemebr 1999\n");
    fprintf (stderr, "\n"); */
    fprintf (stderr, "Authors: original version -  H.Mitasova, L.Mitas\n");
    fprintf (stderr, "         GRASS implementation and segmentation: I.Kosinovsky, D.P. Gerdes\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "Methods used in this program are described in the following papers:\n");
    fprintf (stderr, "Mitasova, H., and  Mitas, L., 1993,\n");
    fprintf (stderr, "Interpolation by Regularized Spline with Tension:\n");
    fprintf (stderr, "I. Theory  and  implementation.  Mathematical Geology, 25, 641-655.\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "Mitasova, H., and Hofierka, L., 1993\n");
    fprintf (stderr, "Interpolation by Regularized Spline with Tension:\n");
    fprintf (stderr, "II. Application to terrain modeling and surface   geometry  analysis.\n");
    fprintf (stderr, "Mathematical Geology, 25, 657-669.\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "Mitasova, H., Mitas, L., Brown, W.M., Gerdes, D.P., Kosinovsky, I.,\n");
    fprintf (stderr, "Baker, T., 1995, Modeling spatially and temporally\n");
    fprintf (stderr, "distributed phenomena: New methods and tools for GRASS GIS.\n");
    fprintf (stderr, "International Journal of Geographic Information Systems,V(9), No(4).\n");
    fprintf (stderr, "(special issue on Integration of GIS and Environmental Modeling)\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "The postscript versions of these papers are available via Internet at\n");
    fprintf (stderr, "http://www2.gis.uiuc.edu:2280/modviz/papers/listsj.html\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "Please cite these references in publications where the results of this\n");
    fprintf (stderr, "program were used.\n");
    fprintf (stderr, "\n");
    fprintf (stderr, "\n");


  parm.input = G_define_option ();
  parm.input->key = "input";
  parm.input->type = TYPE_STRING;
  parm.input->required = YES;
  parm.input->gisprompt = "old,dig,vector";
  parm.input->description = "Name of the vector file with input data";

  flag.cat = G_define_flag ();
  flag.cat->key = 'c';
  flag.cat->description = "Use category data instead of attribute";

  flag.iselev = G_define_flag ();
  flag.iselev->key = 'r';
  flag.iselev->description = "Do zero attributes/cats represent elevation?";

  parm.dmax = G_define_option ();
  parm.dmax->key = "dmax";
  parm.dmax->type = TYPE_DOUBLE;
  parm.dmax->required = NO;
  parm.dmax->answer = dmaxchar;
  parm.dmax->description = "Maximum distance between points ";

  parm.dmin = G_define_option ();
  parm.dmin->key = "dmin";
  parm.dmin->type = TYPE_DOUBLE;
  parm.dmin->required = NO;
  parm.dmin->answer = dminchar;
  parm.dmin->description = "Minimum distance between points ";


  parm.devi = G_define_option ();
  parm.devi->key = "devi";
  parm.devi->type = TYPE_STRING;
  parm.devi->required = NO;
  parm.devi->gisprompt = "new,site_lists,sites";
  parm.devi->description = "Name of the output deviations site file";

  parm.elev = G_define_option ();
  parm.elev->key = "elev";
  parm.elev->type = TYPE_STRING;
  parm.elev->required = NO;
  parm.elev->gisprompt = "new,cell,raster";
  parm.elev->description = "Output z-file (elevation)";

  flag.deriv = G_define_flag ();
  flag.deriv->key = 'd';
  flag.deriv->description = "Output partial derivatives instead";

  parm.slope = G_define_option ();
  parm.slope->key = "slope";
  parm.slope->type = TYPE_STRING;
  parm.slope->required = NO;
  parm.slope->gisprompt = "new,cell,raster";
  parm.slope->description = "Slope";

  parm.aspect = G_define_option ();
  parm.aspect->key = "aspect";
  parm.aspect->type = TYPE_STRING;
  parm.aspect->required = NO;
  parm.aspect->gisprompt = "new,cell,raster";
  parm.aspect->description = "Aspect";

  parm.pcurv = G_define_option ();
  parm.pcurv->key = "pcurv";
  parm.pcurv->type = TYPE_STRING;
  parm.pcurv->required = NO;
  parm.pcurv->gisprompt = "new,cell,raster";
  parm.pcurv->description = "Profile curvature";

  parm.tcurv = G_define_option ();
  parm.tcurv->key = "tcurv";
  parm.tcurv->type = TYPE_STRING;
  parm.tcurv->required = NO;
  parm.tcurv->gisprompt = "new,cell,raster";
  parm.tcurv->description = "Tangential curvature";

  parm.mcurv = G_define_option ();
  parm.mcurv->key = "mcurv";
  parm.mcurv->type = TYPE_STRING;
  parm.mcurv->required = NO;
  parm.mcurv->gisprompt = "new,cell,raster";
  parm.mcurv->description = "Mean curvature";

  parm.maskmap = G_define_option ();
  parm.maskmap->key = "maskmap";
  parm.maskmap->type = TYPE_STRING;
  parm.maskmap->required = NO;
  parm.maskmap->gisprompt = "old,cell,raster";
  parm.maskmap->description = "Name of the raster file used as mask";

  parm.zmult = G_define_option ();
  parm.zmult->key = "zmult";
  parm.zmult->type = TYPE_DOUBLE;
  parm.zmult->answer = G_store(ZMULT);
  parm.zmult->required = NO;
  parm.zmult->description = "Conversion factor for z-values";

  parm.fi = G_define_option ();
  parm.fi->key = "tension";
  parm.fi->type = TYPE_DOUBLE;
  parm.fi->answer = G_store(TENSION);
  parm.fi->required = NO;
  parm.fi->description = "Tension";

  parm.rsm = G_define_option ();
  parm.rsm->key = "smooth";
  parm.rsm->type = TYPE_DOUBLE;
  parm.rsm->answer = G_store(SMOOTH);
  parm.rsm->required = NO;
  parm.rsm->description = "Smoothing parameter";

  parm.segmax = G_define_option ();
  parm.segmax->key = "segmax";
  parm.segmax->type = TYPE_INTEGER;
  parm.segmax->answer = G_store(MAXSEGM);
  parm.segmax->required = NO;
  parm.segmax->description = "Max number of points in segment";

  parm.npmin = G_define_option ();
  parm.npmin->key = "npmin";
  parm.npmin->type = TYPE_INTEGER;
  parm.npmin->answer = G_store(MINPOINTS);
  parm.npmin->required = NO;
  parm.npmin->description = "Min number of points for interpolation(>segmax)";

  parm.theta = G_define_option ();
  parm.theta ->key = "theta";
  parm.theta ->type = TYPE_DOUBLE;
  parm.theta ->required = NO;
  parm.theta ->description = "Anisotropy angle (in degrees)";

  parm.scalex = G_define_option ();
  parm.scalex ->key = "scalex";
  parm.scalex ->type = TYPE_DOUBLE;
  parm.scalex ->required = NO;
  parm.scalex ->description = "Anisotropy scaling factor";

  parm.treefile = G_define_option ();
  parm.treefile->key = "treefile";
  parm.treefile->type = TYPE_STRING;
  parm.treefile->required = NO;
  parm.treefile->gisprompt = "new,dig,vector";
  parm.treefile->description = "Output vector file showing segmentation";

  parm.overfile = G_define_option ();
  parm.overfile->key = "overfile";
  parm.overfile->type = TYPE_STRING;
  parm.overfile->required = NO;
  parm.overfile->gisprompt = "new,dig,vector";
  parm.overfile->description = "Output vector file showing overlapping segments";

  flag.cprght = G_define_flag ();
  flag.cprght->key = 't';
  flag.cprght->description = "Use dnorm independent tension";

  if (G_parser (argc, argv))
    exit (1);

  per = 1;
  input = parm.input->answer;
  maskmap = parm.maskmap->answer;
  elev = parm.elev->answer;
  devi = parm.devi->answer;
  slope = parm.slope->answer;
  aspect = parm.aspect->answer;
  pcurv = parm.pcurv->answer;
  tcurv = parm.tcurv->answer;
  mcurv = parm.mcurv->answer;
  treefile = parm.treefile->answer;
  overfile = parm.overfile->answer;


  if ((elev == NULL) && (pcurv == NULL) && (tcurv == NULL) && (mcurv == NULL)
      && (slope == NULL) && (aspect == NULL) && (devi == NULL))
    fprintf (stderr, "Warning -- you are not outputing any raster or site files\n");

  cond2 = ((pcurv != NULL) || (tcurv != NULL) || (mcurv != NULL));
  cond1 = ((slope != NULL) || (aspect != NULL) || cond2);
  deriv = flag.deriv->answer;
  dtens = flag.cprght->answer;

  ertre = 0.1;
  sscanf (parm.dmax->answer, "%lf", &dmax);
  sscanf (parm.dmin->answer, "%lf", &dmin);
  sscanf (parm.fi->answer, "%lf", &fi);
  sscanf (parm.rsm->answer, "%lf", &rsm);
  sscanf (parm.segmax->answer, "%d", &KMAX);
  sscanf (parm.npmin->answer, "%d", &npmin);
  sscanf (parm.zmult->answer, "%lf", &zmult);

  if (static_cast<bool>(parm.theta->answer) != static_cast<bool>(parm.scalex->answer))
    G_fatal_error("Using anisotropy requires both theta and scalex");
  if (parm.theta->answer)
  {
    sscanf(parm.theta->answer, "%lf", &theta);
    sscanf(parm.scalex->answer, "%lf", &scalex);
  }
  if (!std::isfinite(dmin) || !std::isfinite(dmax) || dmin < 0 || dmax <= 0)
    G_fatal_error("Point spacings must be finite, with positive dmax and nonnegative dmin");
  if (KMAX < 1 || npmin <= KMAX || npmin > std::numeric_limits<int>::max() - 50)
    G_fatal_error("npmin must exceed a positive segmax");

  if (npmin > MAXPOINTS - 50)
    KMAX2 = npmin + 50;
  else
    KMAX2 = MAXPOINTS;

  dmin = dmin * dmin;

  KMIN = npmin;
  az = G_alloc_vector (n_cols + 1);
  if (!az)
  {
    G_fatal_error ("Not enough memory for az");
  }
  if (cond1)
  {
    adx = G_alloc_vector (n_cols + 1);
    if (!adx)
    {
      G_fatal_error ("Not enough memory for adx");
    }
    ady = G_alloc_vector (n_cols + 1);
    if (!ady)
    {
      G_fatal_error ("Not enough memory for ady");
    }
    if (cond2)
    {
      adxx = G_alloc_vector (n_cols + 1);
      if (!adxx)
      {
	G_fatal_error ("Not enough memory for adxx");
      }
      adyy = G_alloc_vector (n_cols + 1);
      if (!adyy)
      {
	G_fatal_error ("Not enough memory for adyy");
      }
      adxy = G_alloc_vector (n_cols + 1);
      if (!adxy)
      {
	G_fatal_error ("Not enough memory for adxy");
      }
    }
  }
  if ((data = quad_data_new (x_orig, y_orig, xm, ym, n_rows, n_cols, 0, KMAX)) == NULL)
    G_fatal_error ("cannot create quaddata");
  if ((functions = MT_functions_new (quad_compare, quad_divide_data, quad_add_data, quad_intersect, quad_division_check, quad_get_points)) == NULL)

    G_fatal_error ("cannot create quadfunc");

  if ((tree = MT_tree_new (data, NULL, NULL, 0)) == NULL)
    G_fatal_error ("cannot create tree");
  root = tree;

  if ((info = MT_tree_info_new (root, functions, dmin, KMAX)) == NULL)
    G_fatal_error ("cannot create tree info");

  char search_mapsets[] = "";
  mapset = G_find_vector(input, search_mapsets);
  if (!mapset)
    G_fatal_error("Could not find vector file <%s>", input);

  open_check = Vect_open_old(&Map, input, mapset);
  if (open_check < 1)
    G_fatal_error("Could not open vector file <%s>", input);
  std::unique_ptr<Map_info, decltype(&Vect_close)> input_map(&Map, Vect_close);
  if (open_check < 2)
    clean_fatal_error("Run v.support on the input vector before interpolating");

  if (flag.cat->answer && G_read_vector_cats(input, mapset, &cats) < 0)
    clean_fatal_error("Could not read the input vector categories");
  const std::unique_ptr<Categories, decltype(&G_free_cats)> input_categories(
    flag.cat->answer ? &cats : nullptr, G_free_cats);

  /* We can't read the input file's TimeStamp as we haven't loaded it. */
  /*   As a TimeStamp structure is needed for IL_init_params_2d(),     */
  /*   we just set it to NULL for now.                                 */
  inhead.time = (struct TimeStamp*)NULL;
  inhead.stime = NULL;

  if (devi != NULL)
  {
    deviations.reset(G_fopen_sites_new(devi));
    fddevi = deviations.get();
    if (!fddevi)
      clean_fatal_error("Unable to open the deviations site list");

    devihead = {};
    devihead.name = devi;
    std::string description = "Deviations at samples from " + std::string(input);
    devihead.desc = description.data();
    devihead.time = inhead.time;
    devihead.stime = inhead.stime;
    if (G_site_put_head(fddevi, &devihead) != 0 || ferror(fddevi))
      clean_fatal_error("Unable to write the deviations site header");
  }

  ertot = 0.;
  if (per)
    fprintf(stderr, "Percent complete: ");
  const RasterScratch scratch(n_rows, n_cols, {elev, slope, aspect, pcurv, tcurv, mcurv});

  IL_init_params_2d (&params, NULL, 1, 1, zmult, KMIN, KMAX, maskmap, n_rows, n_cols,
	  az, adx, ady, adxx, adyy, adxy, fi, KMAX2, SCIK1, SCIK2, SCIK3,
		     rsm, elev, slope, aspect, pcurv, tcurv, mcurv, dmin, x_orig, y_orig, deriv,theta, scalex,
		     scratch.get(SplineRaster::elevation), scratch.get(SplineRaster::slope),
                     scratch.get(SplineRaster::aspect), scratch.get(SplineRaster::profile),
                     scratch.get(SplineRaster::tangential), scratch.get(SplineRaster::mean),
                     fddevi, inhead.time);

  IL_init_func_2d (&params, IL_grid_calc_2d, IL_matrix_create, IL_check_at_points_2d,
		 IL_secpar_loop_2d, IL_crst, IL_crstg, IL_write_temp_2d);

  totsegm = IL_vector_input_data_2d (&params, &Map, flag.cat->answer ? &cats : NULL,
				     flag.iselev->answer, info, &xmin, &xmax, &ymin, &ymax, &zmin, &zmax, &NPOINT, &dmax);
  if (totsegm <= 0)
    clean_fatal_error ("Input failed");
  if (Vect_close(input_map.release()) != 0)
    clean_fatal_error("Unable to close the input vector");

  if (treefile)
    write_tree_map(treefile, "Quad tree", x_orig, y_orig);

  disk = disk + totsegm * sizeof (int) * 4;
  sdisk = sdisk + totsegm * sizeof (int) * 4;
  if (elev != NULL)
    ddisk += disk;
  if (slope != NULL)
    sddisk += sdisk;
  if (aspect != NULL)
    sddisk += sdisk;
  if (pcurv != NULL)
    ddisk += disk;
  if (tcurv != NULL)
    ddisk += disk;
  if (mcurv != NULL)
    ddisk += disk;
  ddisk += sddisk;
  fprintf (stderr, "\n");
  fprintf (stderr, "Processing all selected output files \n");
  fprintf (stderr, "will require %zu bytes of disk space for temp files \n", ddisk
    );
  fprintf (stderr, "\n");

  deltx = xmax - xmin;
  delty = ymax - ymin;
  if (NPOINT <= 0)
    clean_fatal_error("No vector points are available for interpolation");
  dnorm = std::sqrt((deltx * delty * KMIN) / NPOINT);
  if (!std::isfinite(dnorm) || dnorm <= 0)
    clean_fatal_error("The input points do not span a two-dimensional area");

   if(dtens)
 {
  params.fi = params.fi * dnorm / 1000.;
  fprintf (stderr, "dnorm = %f, rescaled tension = %f\n", dnorm, params.fi);
  }


  bitmask = IL_create_bitmask (&params);
  if (totsegm <= 0)
    clean_fatal_error ("Input failed");

  ertot = 0.;
  if (per)
    fprintf (stderr, "Percent complete: ");
  if (IL_interp_segments_2d (&params, info, info->root, bitmask,
		      zmin, zmax, &zminac, &zmaxac, &gmin, &gmax, &c1min,
	     &c1max, &c2min, &c2max, &ertot, totsegm, n_cols, dnorm) < 0)

    clean_fatal_error ("Interp_segmets failed");

  G_free_vector (az);
  if (cond1)
  {
    G_free_vector (adx);
    G_free_vector (ady);
    if (cond2)
    {
      G_free_vector (adxx);
      G_free_vector (adyy);
      G_free_vector (adxy);
    }
  }
  ii = IL_output_2d (&params, &cellhd, zmin, zmax, zminac, zmaxac, c1min, c1max, c2min, c2max,
		     gmin, gmax, ertot, input, dnorm, dtens, 1, NPOINT);
  if (ii < 0)
    clean_fatal_error ("Cannot write cell files -- try to increase resolution");
  if (overfile)
    write_tree_map(overfile, "Overlap segments", x_orig, y_orig);

  if (deviations && fclose(deviations.release()) != 0)
    clean_fatal_error("Unable to close the deviations site list");
  return 0;
}

int main(int argc, char *argv[])
{
  try
  {
    return interpolate(argc, argv);
  }
  catch (const std::exception &error)
  {
    fprintf(stderr, "%s\n", error.what());
    return 1;
  }
}

int print_tree (
  struct multtree *tree,
  double x_orig,double y_orig,
  struct Map_info *Map)
{
  double xarray[5], yarray[5];
  struct line_pnts *Points;
  int j;
  int type = LINE;

  if (tree == NULL)
    return 0;
  if (tree->data == NULL)
    return 0;
  if (tree->leafs != NULL)
  {
    for (j = 0; j < 4; j++)
    {
      print_tree (tree->leafs[j], x_orig, y_orig, Map);
    }
  }
  else
  {
    std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> geometry(
      Vect_new_line_struct(), Vect_destroy_line_struct);
    Points = geometry.get();
    if (!Points)
      clean_fatal_error("Unable to allocate spline tree geometry");
    xarray[0] = ((struct quaddata *) (tree->data))->x_orig + x_orig;
    yarray[0] = ((struct quaddata *) (tree->data))->y_orig + y_orig;
    xarray[1] = xarray[0];
    yarray[3] = yarray[0];
    xarray[3] = ((struct quaddata *) (tree->data))->xmax + x_orig;
    yarray[1] = ((struct quaddata *) (tree->data))->ymax + y_orig;
    yarray[2] = yarray[1];
    xarray[2] = xarray[3];
    yarray[4] = yarray[0];
    xarray[4] = xarray[0];
    if (0 > Vect_copy_xy_to_pnts (Points, xarray, yarray, 5))
      clean_fatal_error ("Out of memory");
    if (Vect_write_line(Map, type, Points) < 0)
      clean_fatal_error("Unable to write a spline tree boundary");
  }
  return 1;
}



void clean_fatal_error(const char *message)
{
  throw std::runtime_error(message);
}
