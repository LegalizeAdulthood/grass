/*
 * $Id$
 */

/*	Name of program:		v.out.idrisi		*/
/*								*/
/*	Author:							*/
/*		Philip Verhagen					*/
/*		Stichting RAAP					*/
/*		Plantage Muidergracht 14			*/
/*		1018 TV Amsterdam				*/
/*		THE NETHERLANDS					*/
/*		e-mail: motte@xs4all.nl				*/
/*								*/
/*								*/
/* This program is an export routine to create IDRISI ascii	*/
/* vector files from GRASS binary vector files; the user is	*/
/* asked for the data type, the GRASS input file and the prefix	*/
/* for the resulting IDRISI .vec and .dvc files; optionally,	*/
/* the .dvc file can be written in IDRISI v.3 format as opposed	*/
/* to the standard v.4 format. The resulting exportfiles are	*/
/* stored in a directory called $LOCATION/idrisi.		*/
/*								*/
/* NO MANUAL PAGES PROVIDED YET!!!				*/
     
#include "gis.h"
#include "Vect.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <string>

int main(int argc, char *argv[])

{
    int i, j;

    char any_mapset[] = "";
    const char *ref_units = "m";

    struct Map_info map;

	struct GModule *module;
	struct Flag *version_3;
	struct Option *type;
	struct Option *in;
	struct Option *out;

	G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Export routine from GRASS to IDRISI.";

	version_3 = G_define_flag();
	version_3->key = 'o';
	version_3->description = "IDRISI version 3 export";

/* The .dvc file in IDRISI version 3 is different from version 4! */

	type = G_define_option();
	type->key = "type";
	type->type = TYPE_STRING;
	type->description = "maptype";
	type->required = YES;
	type->answer = "polygon";
	type->options = "polygon,line,point";

/* vector files in IDRISI can not be of 'mixed' types */

	in = G_define_option();
	in->type = TYPE_STRING;
	in->key = "input";
	in->description = "input vector file";
	in->required = YES;
	
	out = G_define_option();
	out->type = TYPE_STRING;
	out->key = "output";
	out->description = "prefix for resulting .vec and .dvc files";
	out->required = YES;

	if (G_parser(argc,argv))
		exit(1);

    char *grass_map = in->answer;
    const char *idrisi_map = out->answer;
    char *mapset = G_find_vector2(grass_map, any_mapset);
    if (!mapset)
        G_fatal_error("Could not find vector file <%s>", grass_map);

    if (Vect_open_old(&map, grass_map, mapset) != 2)
        G_fatal_error("Vector file <%s> needs topology. Run v.support first.", grass_map);

    std::string vec_file = std::string(idrisi_map) + ".vec";
    FILE *idrisi_vec = G_fopen_new("idrisi", vec_file.data());
    if (!idrisi_vec)
        G_fatal_error("Could not create IDRISI vector file <%s>", vec_file.c_str());

    std::string dvc_file = std::string(idrisi_map) + ".dvc";
    FILE *idrisi_dvc = G_fopen_new("idrisi", dvc_file.data());
    if (!idrisi_dvc)
        G_fatal_error("Could not create IDRISI metadata file <%s>", dvc_file.c_str());

    const struct dig_head &v_head = map.head;
    const char *units = G_database_unit_name(0);
    if (strcmp(units, "foot") == 0)
        ref_units = "ft";
    else if (strcmp(units, "degree") == 0)
        ref_units = "deg";

/* in order to enter a valid IDRISI format for the reference units, it
   is assumed that GRASS only knows meters, feet and degrees; the information
   in the GRASS Programmer's Manual was not sufficient to find out if more
   types of units are supported. IDRISI knows also "mi", "km" and "rad" */

	if (version_3->answer != 0) {

	fprintf (idrisi_dvc, "title       : %s\n", idrisi_map);
	fprintf (idrisi_dvc, "data type   : real\n");

/* the data type HAS to be real for IDRISI to recognize the file */

	fprintf (idrisi_dvc, "file type   : ascii\n"); 

/* there is also a binary file type in IDRISI */

	fprintf (idrisi_dvc, "object type : %s\n", type->answer);
	fprintf (idrisi_dvc, "coord. span : 1.000000000e+00\n");
	fprintf (idrisi_dvc, "coord. unit : %s\n", ref_units);
	fprintf (idrisi_dvc, "min X       : %.9e\n", v_head.W);
	fprintf (idrisi_dvc, "max X       : %.9e\n", v_head.E);
	fprintf (idrisi_dvc, "min Y       : %.9e\n", v_head.S);
	fprintf (idrisi_dvc, "max Y       : %.9e\n", v_head.N);

/* the format of the coordinates has a MAXIMUM size of .9e, but any number
   with less than 16 positions will be accepted */

	}
	else

/* create version 4 .dvc file */

	{

	fprintf (idrisi_dvc, "file title  : %s\n", idrisi_map);
	fprintf (idrisi_dvc, "id type     : real\n");
	fprintf (idrisi_dvc, "file type   : ascii\n");
	fprintf (idrisi_dvc, "object type : %s\n", type->answer);
	
    const char *ref_system;
    switch (G_projection()) {
    case PROJECTION_SP:
        ref_system = "plane";
        break;
    case PROJECTION_LL:
        ref_system = "lat/long";
        break;
    default:
        ref_system = "other";
        break;
    }

/* these three are the only ones accepted by IDRISI */

	fprintf (idrisi_dvc, "ref. system : %s\n", ref_system);
	fprintf (idrisi_dvc, "ref. units  : %s\n", ref_units);
	fprintf (idrisi_dvc, "unit dist.  : 1.000000000e+00\n");
	fprintf (idrisi_dvc, "min X       : %.9e\n", v_head.W);
	fprintf (idrisi_dvc, "max X       : %.9e\n", v_head.E);
	fprintf (idrisi_dvc, "min Y       : %.9e\n", v_head.S);
	fprintf (idrisi_dvc, "max Y       : %.9e\n", v_head.N);
	fprintf (idrisi_dvc, "pos'n error : unknown\n");

/* position error and resolution don't have to be specified as a number */

	fprintf (idrisi_dvc, "resolution  : unknown\n");
	}

    struct line_pnts *points = Vect_new_line_struct();
    if (strcmp(type->answer, "polygon") == 0) {
        const int areas = V2_num_areas(&map);
        for (i = 1; i <= areas; ++i) {
            if (Vect_get_area_points(&map, i, points) < 0)
                continue;
            fprintf(idrisi_vec, "%d %d\n", V2_area_att(&map, i), points->n_points);
            for (j = 0; j < points->n_points; ++j)
                fprintf(idrisi_vec, " %.9e %.9e\n", points->x[j], points->y[j]);
        }
    }
    else {
        /* A separate routine might be written to directly convert site_lists
           to IDRISI point files. */
        const bool point = strcmp(type->answer, "point") == 0;
        const int lines = V2_num_lines(&map);
        for (i = 1; i <= lines; ++i) {
            const int kind = V2_read_line(&map, points, i);
            if (kind < 0 || !points->n_points || point != (kind == DOT))
                continue;
            const int count = point ? 1 : points->n_points;
            fprintf(idrisi_vec, "%d %d\n", V2_line_att(&map, i), count);
            for (j = 0; j < count; ++j)
                fprintf(idrisi_vec, " %.9e %.9e\n", points->x[j], points->y[j]);
        }
    }

    fprintf(idrisi_vec, "0 0\n");
    const bool vector_ok = fclose(idrisi_vec) == 0;
    const bool metadata_ok = fclose(idrisi_dvc) == 0;
    Vect_destroy_line_struct(points);
    Vect_close(&map);

    if (!vector_ok || !metadata_ok)
        G_fatal_error("Could not finish IDRISI export <%s>", idrisi_map);
    return EXIT_SUCCESS;
}
