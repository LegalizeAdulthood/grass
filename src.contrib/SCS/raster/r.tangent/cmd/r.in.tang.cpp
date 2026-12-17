#include <stdio.h>
#include <stdlib.h>
#include "gis.h"
#include <sys/types.h>
#include <sys/stat.h>

#ifdef HAVE_UNISTD_H
#endif

#include "config.h"

#define COLORMAX 255
#define COLORMIN 0

int main (int argc, char *argv[])
{
	FILE       *inpfp;
	char *name, *mapset;
	int Verbose;
	struct Cell_head cellhd{};
	struct Colors colors;
    /* CMD stores a 32-bit length, two 256-byte names and big-endian words. */
    unsigned char header[4 + 2 * 256 + 20];

	float factor;

	struct Option *inopt, *outopt;
	struct Flag *vflag;
	struct GModule *module;

	G_gisinit(argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Imports Tangent raster data into GRASS raster map layer";

	inopt = G_define_option();
	inopt->key		= "cmd";
	inopt->type		= TYPE_STRING;
	inopt->required		= YES;
	inopt->gisprompt	= "mapset,cell,CMD";
	inopt->description	= "Name of Tangent CMD file.";

	outopt = G_define_option();
	outopt->key		= "data";
	outopt->type		= TYPE_STRING;
	outopt->required	= YES;
	outopt->gisprompt	= "mapset,cell,DATA";
	outopt->description	= "Name of Tangent DATA file.";

	vflag = G_define_flag();
	vflag->key		= 'v';
	vflag->description	= "Verbose mode on.";

	if(G_parser(argc, argv))
		exit(-1);

	Verbose = (vflag->answer);

	name = inopt->answer;
	mapset = G_mapset();
	if ((inpfp = G_fopen_old("cell", name, mapset)) == NULL)
		G_fatal_error("Can't open input file.");
	G_init_colors(&colors);
	G_make_grey_scale_colors(&colors, COLORMIN, COLORMAX);
	if (Verbose)
		fprintf(stderr, "Reading %s...\n", name);
    if (fread(header, 1, sizeof(header), inpfp) != sizeof(header))
        G_fatal_error("Tangent CMD header is truncated");
    fclose(inpfp);
    const unsigned int first_word = 4 + 2 * 256;
    const auto word = [&](unsigned int index) {
        const unsigned int at = first_word + index * 2;
        return static_cast<int>(header[at]) * 256 + header[at + 1];
    };
    const int y_start = word(0);
    const int y_end = word(1);
    const int x_start = word(2);
    const int x_end = word(3);
    const int output_density = word(7);
    if (y_start >= y_end || x_start >= x_end || output_density <= 0)
        G_fatal_error("Tangent raster dimensions or density are invalid");

	if (Verbose)
		fprintf(stderr,"y_start=%d y_end=%d x_start=%d x_end=%d \n",
		    y_start, y_end, x_start, x_end);
	factor = (float)output_density / 1000.0;
	if (Verbose)
		fprintf(stderr,"output_density=%d, calculated factor=%f\n",output_density, factor);

	cellhd.zone = G_zone();
	cellhd.proj = G_projection();
	cellhd.rows = cellhd.north = (int)((float)(y_end - y_start) * factor);
	cellhd.cols = cellhd.east = (int)((float)(x_end - x_start) * factor);
	cellhd.south = cellhd.west = 0.0;
	cellhd.ns_res = cellhd.ew_res = 1;
	cellhd.format = 0;
	cellhd.compressed = 0;
	if (Verbose)
		fprintf(stderr, "Writing cellhd.\n");
	if(G_put_cellhd(outopt->answer, &cellhd) < 0 )
		G_fatal_error("Could not write cellhd file.");
	if (Verbose)
		fprintf(stderr, "Writing greyscale color table.\n");
	if(G_write_colors(outopt->answer, mapset, &colors) < 0 )
		G_fatal_error("Could not write color file.");
	G_free_colors(&colors);
	if (Verbose)
		fprintf(stderr, "done.\n");

	exit(0);
}
