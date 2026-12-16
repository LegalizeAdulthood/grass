#include <stdlib.h>
#include <filesystem>
#include <string>
#include "gis.h"
#include "dig_atts.h"
#include "Vect.h"
#include "run_command.h"
#include "transects.h"

static struct Map_info map;
static struct line_pnts *points;
static FILE *attfd;
static struct Categories cats;
static int first;
static char *vectfile;


static double dmin (double a, double b)
{
    return a < b ? a : b;
}

static double dmax (double a, double b)
{
    return a > b ? a : b;
}

int openvect (char *name, char *title)
{

    vectfile=name;
    if (Vect_open_new (&map, vectfile) < 0) {
      fprintf (stderr, "WARNING: can't open vector map\n");
      exit(1);
    }
    points = Vect_new_line_struct();
    if ((attfd = G_fopen_new ("dig_att", vectfile)) == NULL) {
      fprintf (stderr, "WARNING: can't open vector file\n");
      exit(1);
    }
    G_init_cats ((CELL)0,title,&cats);
    first = 1;

    return 0;
}

int writeline (double *x, double *y, int n, double xmid, double ymid, CELL cat, char *label)
{
    int i;
    int type;
    char ttype;

    if (n>2) {
      type = AREA;
      ttype = 'A';
    }
    else {
      type = LINE;
      ttype = 'L';
    }

    if (first) {
	map.head.E = x[0];
	map.head.N = y[0];
	map.head.W = x[0];
	map.head.S = y[0];
	first = 0;
      }
    for (i=0; i<n; i++) {
	map.head.E = dmax(x[i],map.head.E);
	map.head.N = dmax(y[i],map.head.N);
	map.head.W = dmin(x[i],map.head.W);
	map.head.S = dmin(y[i],map.head.S);
      }

    if (Vect_copy_xy_to_pnts(points, x, y, n) < 0 ||
        Vect_write_line(&map, type, points) < 0 ||
        write_att(attfd, ttype, xmid, ymid, cat) < 0)
      G_fatal_error("Cannot write transect category %d", cat);

    G_set_cat (cat, label, &cats);

    return 0;
}

int closevect (void)
{
    if (fclose(attfd) != 0)
      G_fatal_error("Cannot finish vector attributes");
    Vect_close(&map);
    Vect_destroy_line_struct(points);
    G_write_vector_cats(vectfile, &cats);
    G_free_cats(&cats);

/* build topology. -r will fill out header with a good region */
    const std::string program = (std::filesystem::path(G_gisbase()) /
        "etc" / ("v.build" GRASS_EXECUTABLE_SUFFIX)).string();
    const int status = run_command(program, {program, "-r", std::string("map=") + vectfile});
    return status < 0 ? EXIT_FAILURE : status;
}
