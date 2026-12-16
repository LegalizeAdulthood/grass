/*
 * $Id$
 *
 * PROGRAM:     v.in.gshhs (based on gshhstograss.c)
 * AUTHOR:      Simon Cox (simon@ned.dem.csiro.au) & (gshhstograss.c)
 * 		Paul Wessel (wessel@soest.hawaii.edu) & (gshhstograss.c)
 *		Bob Covill <bcovill@tekmap.ns.ca> (v.in.gshhs)
 * DATE:	December 22, 2000
 * PURPOSE:	To extract GRASS binary vector data from binary gshhs
 *		shoreline data as described in the Wessel, P., and W.H.F.
 * 		High-resolution Shoreline Database, J. Geophys. Res., 101,
 *		8741-8743, 1999.
 *		http://www.soest.hawaii.edu/wessel/hshhs/gshhs.html
 */

/*uncomment next line to get debug output*/
/*
#define DEBUG
*/

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
#include <string.h>
#include <time.h>

#include "gis.h"
#include "Vect.h"
#include "gprojects.h"
#include "dig_atts.h"
#include "run_command.h"

/* For byte swapping on little-endian systems, decode the big-endian record. */
static std::int32_t gshhs_int(const unsigned char *bytes)
{
    const std::uint32_t bits = (std::uint32_t(bytes[0]) << 24) |
        (std::uint32_t(bytes[1]) << 16) | (std::uint32_t(bytes[2]) << 8) | bytes[3];
    const std::int64_t value = bits < 0x80000000u
        ? static_cast<std::int64_t>(bits)
        : static_cast<std::int64_t>(bits) - 0x100000000LL;
    return static_cast<std::int32_t>(value);
}

static void project(double &x, double &y, pj_info &from, pj_info &to)
{
    if (pj_do_proj(&x, &y, &from, &to) < 0)
        G_fatal_error("Cannot project GSHHS coordinates");
}

static void save_segment(struct Map_info &map, struct line_pnts *points,
                         FILE *attributes, struct Categories &cats, int type,
                         int &category, char *label,
                         std::vector<double> &x, std::vector<double> &y)
{
    /* Write if within limits. A segment needs at least two vertices. */
    if (x.size() >= 2) {
        if (Vect_copy_xy_to_pnts(points, x.data(), y.data(),
                                 static_cast<int>(x.size())) < 0)
            G_fatal_error("Out of memory");
        if (Vect_write_line(&map, type, points) < 0 ||
            write_att(attributes, 'L', x[1], y[1], category) < 0)
            G_fatal_error("Cannot write GSHHS vector segment");
        G_set_cat(category, label, &cats);
        ++category;
    }
    x.clear();
    y.clear();
}

int main(int argc, char **argv)
{
    double minx = -180., maxx = 180., miny = -90., maxy = 90.;
    double minx_u, maxx_u, miny_u, maxy_u;
    char *dataname, *outname;
    const char *progname = argv[0];
    static char slevel[][32] =
        { "null", "land", "lake", "island_in_lake", "pond_in_island_in_lake" };
    FILE *fp, *dig_att;
    int cnt = 1;
    struct pj_info info_in = {}, info_out = {};
    int day, yr;
    char date[25], mon[4];
    int type, zone;
    struct line_pnts *Points;
    struct Map_info VectMap;
    struct Cell_head region;
    struct Categories cats;
    struct
    {
	struct Option *input, *output, *n, *s, *e, *w;
    } parm;
    struct
    {
	struct Flag *g, *support, *a;
    } flag;
    struct GModule *module;

    G_gisinit(argv[0]);

    /* Set description */
    module = G_define_module();
    module->description = ""
	"Imports Global Self-consistent Hierarchical High-resolution Shoreline (GSHHS) vector data";

    parm.input = G_define_option();
    parm.input->key = "input";
    parm.input->type = TYPE_STRING;
    parm.input->required = YES;
    parm.input->gisprompt = "old,cell,raster";
    parm.input->description = "Name of Binned Shoreline File";

    parm.output = G_define_option();
    parm.output->key = "output";
    parm.output->type = TYPE_STRING;
    parm.output->required = YES;
    parm.output->gisprompt = "old,cell,raster";
    parm.output->description = "Name for Output Vector";

    parm.n = G_define_option();
    parm.n->key = "n";
    parm.n->type = TYPE_DOUBLE;
    parm.n->required = NO;
    parm.n->description = "North Limit";

    parm.s = G_define_option();
    parm.s->key = "s";
    parm.s->type = TYPE_DOUBLE;
    parm.s->required = NO;
    parm.s->description = "South Limit";

    parm.e = G_define_option();
    parm.e->key = "e";
    parm.e->type = TYPE_DOUBLE;
    parm.e->required = NO;
    parm.e->description = "East Limit";

    parm.w = G_define_option();
    parm.w->key = "w";
    parm.w->type = TYPE_DOUBLE;
    parm.w->required = NO;
    parm.w->description = "West Limit";

    flag.g = G_define_flag();
    flag.g->key = 'g';
    flag.g->description = "Get Coordinates from Current GRASS Region";

    flag.support = G_define_flag();
    flag.support->key = 's';
    flag.support->description =
	"Automatically run \"v.support\" on vector file";

    flag.a = G_define_flag();
    flag.a->key = 'a';
    flag.a->description =
	"Import shoreline as line type Area (default = line)";

    if (G_parser(argc, argv))
	exit(1);

/* Get Parameters */
    dataname = parm.input->answer;
    outname = parm.output->answer;

    G_get_window(&region);
    zone = region.zone;

    const bool reproject = region.proj != PROJECTION_LL;

/* Get Coordinates from command line or from the Current Region. */
    if (flag.g->answer) {
        minx = region.west;
        maxx = region.east;
        miny = region.south;
        maxy = region.north;
    }
    else {
        if (!parm.w->answer || !parm.e->answer ||
            !parm.s->answer || !parm.n->answer)
            G_fatal_error("%s: Supply n, s, e, and w or use -g", progname);

        minx = atof(parm.w->answer);
        maxx = atof(parm.e->answer);
        miny = atof(parm.s->answer);
        maxy = atof(parm.n->answer);
    }

/* Check Coordinate Accuracy */
    if (minx >= maxx || miny >= maxy)
        G_fatal_error("Invalid GSHHS bounds");

    minx_u = minx;
    maxx_u = maxx;
    miny_u = miny;
    maxy_u = maxy;
    if (reproject) {
/* Out Info */
        struct Key_Value *out_proj_keys = G_get_projinfo();
        struct Key_Value *out_unit_keys = G_get_projunits();
        const int status = pj_get_kv(&info_out, out_proj_keys, out_unit_keys);
        G_free_key_value(out_proj_keys);
        G_free_key_value(out_unit_keys);
        if (status < 0)
            G_fatal_error("Cannot read the current projection");

/* In Info */
/* N.B. GSHHS data is not referenced to any ellipsoid or datum. This
 * limits its precision to several hundred metres. Hence it does not
 * matter which ellipsoid we use in the input projection keys as the
 * precision of the data is less than the maximum error that could be
 * caused by projecting using the 'wrong' ellipsoid.
 * Anyone who understands this better than me feel free to change it.
 * PK March 2003 */
/* set input projection to lat/long w/ same ellipsoid as output */
        info_in.meters = 1.;
        strcpy(info_in.proj, "ll");
        info_in.pj = pj_latlong_from_proj(info_out.pj);
        if (!info_in.pj)
            G_fatal_error("Unable to set up lat/long projection parameters");

        /* Project the NW, NE, SE, and SW corners into longitude and latitude. */
        std::array<double, 4> longitude = {minx, maxx, maxx, minx};
        std::array<double, 4> latitude = {maxy, maxy, miny, miny};
        for (size_t i = 0; i < longitude.size(); ++i)
            project(longitude[i], latitude[i], info_out, info_in);

        /* Get North Max, South Min, East Max, and West Min. */
        const std::pair longitude_limits =
            std::minmax_element(longitude.begin(), longitude.end());
        const std::pair latitude_limits =
            std::minmax_element(latitude.begin(), latitude.end());
        minx = *longitude_limits.first;
        maxx = *longitude_limits.second;
        miny = *latitude_limits.first;
        maxy = *latitude_limits.second;
    }

    fprintf(stderr, "Using Bounds N=%f S=%f E=%f W=%f\n", maxy, miny, maxx,
	    minx);

/* Open Binned Shoreline for Reading */
    if ((fp = fopen(dataname, "rb")) == nullptr)
        G_fatal_error("%s: Could not open <%s>", progname, dataname);

/* Open GRASS Vector File(s) */
    /* Open Binary Vect File */
    if (Vect_open_new(&VectMap, outname) < 0)
        G_fatal_error("Cannot open vector file <%s>", outname);
    /* Open Vect Att File */
    if ((dig_att = G_fopen_new("dig_att", outname)) == nullptr)
        G_fatal_error("Cannot open vector attribute file <%s>", outname);

#ifdef DEBUG
    fprintf(stderr, "MAP NAME:     Global Shorelines\n");
    fprintf(stderr, "DIGIT DATE:   %s\n", G_date());
    fprintf(stderr, "DIGIT NAME:   %s\n", G_whoami());
    fprintf(stderr, "WEST EDGE:    %f\n", minx);
    fprintf(stderr, "EAST EDGE:    %f\n", maxx);
    fprintf(stderr, "SOUTH EDGE:   %f\n", miny);
    fprintf(stderr, "NORTH EDGE:   %f\n", maxy);
#endif

    /* set Vector Line type */
    if (flag.a->answer) {
	/* Import shoreline are area */
	type = AREA;
    }
    else {
	type = LINE;
    }

    /* Initialize Vect struct */
    Points = Vect_new_line_struct();

    /* Initialize category array - dig_cats */
    G_init_cats((CELL) 0, "", &cats);

/* Start Reading Binned Shoreline */
    std::vector<double> x, y;
    unsigned char header[40];
    unsigned char point[8];
    size_t bytes;
/* Read Data Header Record and get # records */
    while ((bytes = fread(header, 1, sizeof(header), fp)) != 0) {
        if (bytes != sizeof(header))
            G_fatal_error("Truncated GSHHS polygon header");
        const int count = gshhs_int(header + 4);
        const int level = gshhs_int(header + 8);
        const bool greenwich = header[36] != 0 || header[37] != 0;
        if (count < 2 || level < 1 || level >= 5)
            G_fatal_error("Invalid GSHHS polygon %d", gshhs_int(header));

/* Got Header now read in data structure */
        for (int vertex = 0; vertex < count; ++vertex) {
            if (fread(point, 1, sizeof(point), fp) != sizeof(point))
                G_fatal_error("Truncated GSHHS polygon data");

            /* Convert from microdegrees to degrees. Only Eurasiafrica needs 270. */
            const int east = gshhs_int(point);
            double longitude = east * 1e-6;
            if ((greenwich && east > 270000000) || longitude > 180.)
                longitude -= 360.;
            double latitude = gshhs_int(point + 4) * 1e-6;

            /* Start test loop for coords inside region */
            if (longitude < maxx && longitude > minx &&
                latitude < maxy && latitude > miny) {
                /* Lat Long Projection needs no coordinate conversion. */
                if (reproject)
                    project(longitude, latitude, info_in, info_out);
                x.push_back(longitude);
                y.push_back(latitude);
            }
            else {
                /* Line goes out of bounds. Write out segment and reset counter. */
                save_segment(VectMap, Points, dig_att, cats, type, cnt, slevel[level], x, y);
            }
        } /* Done with Line */
        save_segment(VectMap, Points, dig_att, cats, type, cnt, slevel[level], x, y);
    } /* Done with File */
    if (ferror(fp))
        G_fatal_error("Cannot read GSHHS input <%s>", dataname);

    G_write_vector_cats(outname, &cats);

/* Write out Vect Header info */
    VectMap.head.orig_scale = 100000l;
/* Format date entry */
    G_strncpy(date, G_date(), 24);
    if (sscanf(date, "%*s%3s%d%*s%d", mon, &day, &yr) == 3)
        snprintf(date, sizeof(date), "%s %d %d", mon, day, yr % 100);

    strcpy(VectMap.head.organization, " ");
    G_strncpy(VectMap.head.date, date, sizeof(VectMap.head.date) - 1);
    G_strncpy(VectMap.head.your_name, G_whoami(), sizeof(VectMap.head.your_name) - 1);
    G_strncpy(VectMap.head.map_name, outname, sizeof(VectMap.head.map_name) - 1);
    strcpy(VectMap.head.line_3, "Binned shoreline imported by v.in.gshhs");

    if (reproject) {
	VectMap.head.W = minx_u;
	VectMap.head.S = miny_u;
	VectMap.head.E = maxx_u;
	VectMap.head.N = maxy_u;
	VectMap.head.plani_zone = zone;
    }
    else {
/* Lat Long Proj */
	VectMap.head.W = minx;
	VectMap.head.S = miny;
	VectMap.head.E = maxx;
	VectMap.head.N = maxy;
	VectMap.head.plani_zone = 0;
    }

    Vect_close(&VectMap);
    Vect_destroy_line_struct(Points);
    G_free_cats(&cats);
    if (reproject) {
        pj_free(info_in.pj);
        pj_free(info_out.pj);
    }

    fclose(fp);
    fclose(dig_att);

    fprintf(stderr, "Import Complete !\n");

    /* If "-s" flag is passed as argument then run "v.support" on */
    /* newly created vector file (output).                        */
    if (flag.support->answer) {
        fprintf(stderr, "Building shoreline topology...\n");
        const std::string program = (std::filesystem::path(G_gisbase()) /
            "etc" / ("v.build" GRASS_EXECUTABLE_SUFFIX)).string();
        const int status = run_command(program, {program, std::string("map=") + outname});
        return status < 0 ? EXIT_FAILURE : status;
    }

    fprintf(stderr, "Run v.support to build topology\n");
    return EXIT_SUCCESS;
}
