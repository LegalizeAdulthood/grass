/* this program makes an elevation cell file from a contour map
** that has been converted to cell form.
** last modified /06/07/91
** by  Chuck Ehlschlaeger
*/

#define MAIN
#include "contour.h"
#include <cstdlib>
#undef MAIN

int
main (int argc, char *argv[])
{
	int	r,c;
	CELL	con1, con2;
	double	d1, d2;
	CELL	*alt_row;
	char	*con_name, *alt_name, *con_mapset, s_f;
	int	file_fd;
	CELL	value;
	struct GModule *module;
	struct Flag *flag1;
	struct Option *opt1, *opt2;

	G_gisinit(argv[0]);

    module = G_define_module();
    module->description =
		"Surface generation program from rasterized contours.";

	opt1 = G_define_option() ;
	opt1->key        = "input" ;
	opt1->type       = TYPE_STRING ;
	opt1->required   = YES ;
	opt1->gisprompt  = "old,cell,raster" ;
	opt1->description= "Name of existing raster map containing contours" ;

	opt2 = G_define_option() ;
	opt2->key        = "output" ;
	opt2->type       = TYPE_STRING ;
	opt2->required   = YES ;
	opt2->gisprompt  = "new,cell,raster" ;
	opt2->description= "Output elevation raster map" ;

	flag1 = G_define_flag() ;
	flag1->key         = 'f' ;
	flag1->description = "Invoke fast, but memory intensive operation" ;

	s_f = 0;
	on = 1;
	off = 0;

	if (G_parser(argc, argv))
		exit(-1);

	con_name = opt1->answer;
	alt_name = opt2->answer;

	if (flag1->answer)
		s_f++;

	char any_mapset[] = "";
	con_mapset = G_find_cell2(con_name, any_mapset);
	if (!con_mapset)
		G_fatal_error ("contour cell file [%s] not found\n", con_name);

	nrows = G_window_rows();
	ncols = G_window_cols();
	i_val_l_f = nrows + ncols;
	if (cseg_open(&con, 16, 16, 8) < 0 || cseg_read_cell(&con, con_name, con_mapset) < 0)
	    G_fatal_error("Unable to cache contour raster");
	alt_row = (CELL *)G_malloc(ncols * sizeof(CELL));
	if (s_f) {
		seen = flag_create (nrows, ncols);
		mask = flag_create (nrows, ncols);
		if (!seen || !mask)
		    G_fatal_error("Unable to allocate contour flags");
	} else {
		if (bseg_open(&bseen, 64, 64, 16) < 0 || bseg_open(&bmask, 64, 64, 16) < 0)
		    G_fatal_error("Unable to cache contour flags");
	}
	if (NULL != G_find_file ("cell", "MASK", G_mapset())) {
		if ((file_fd = G_open_cell_old ("MASK",G_mapset())) < 0)
			G_fatal_error ("Unable to open MASK");
		if (s_f) {
			for (r = 0; r < nrows; r++) {
				if (G_get_map_row_nomask(file_fd, alt_row, r) < 0)
				    G_fatal_error("Unable to read mask row");
				for (c = 0; c < ncols; c++)
					if (!alt_row[c])
						FLAG_SET (mask, r, c);
			}
		} else {
			for (r = 0; r < nrows; r++) {
				if (G_get_map_row_nomask(file_fd, alt_row, r) < 0)
				    G_fatal_error("Unable to read mask row");
				for (c = 0; c < ncols; c++)
					if (!alt_row[c])
						bseg_put (&bmask, &on, r, c);
			}
		}
		G_close_cell (file_fd);
	}
	zero = (NODE *)G_malloc(INIT_AR * sizeof(NODE));
	minc = minr = 0;
	maxc = ncols - 1;
	maxr = nrows - 1;
	array_size = INIT_AR;
	file_fd = G_open_cell_new(alt_name);
	if (file_fd < 0)
		G_fatal_error ("Unable to open output map");
	for (r=0; r<nrows; r++) {
		G_percent (r, nrows, 1);
		for (c=0; c<ncols; c++) {
			if (s_f) {
				if (FLAG_GET(mask, r, c)) {
					G_set_c_null_value(alt_row + c, 1);
					continue;
				}
			} else {
				bseg_get (&bmask, &value, r, c);
				if (value) {
					G_set_c_null_value(alt_row + c, 1);
					continue;
				}
			}
			cseg_get (&con, r, c, &value);
			if (value != 0) {
				alt_row[c] = value;
				continue;
			}
			if (s_f) find_con(r,c,&d1,&d2,&con1,&con2);
			else find_con_slow(r,c,&d1,&d2,&con1,&con2);
			if(con2 > 0)
			    alt_row[c] = (CELL)(d2 * con1 / (d1 + d2) +
				    d1 * con2 / (d1 + d2) + 0.5);
			else alt_row[c] = con1;
		}
		if (G_put_raster_row(file_fd, alt_row, CELL_TYPE) < 0)
		    G_fatal_error("Unable to write interpolated contour row");
	}
	G_percent (r, nrows, 1);
	cseg_close (&con);
	if (s_f) {
		flag_destroy (seen);
		flag_destroy (mask);
	} else {
		bseg_close (&bseen);
		bseg_close (&bmask);
	}
	G_free(alt_row);
	G_free(zero);
	if (G_close_cell(file_fd) < 0)
	    G_fatal_error("Unable to close interpolated contour raster");
	return 0;
}
