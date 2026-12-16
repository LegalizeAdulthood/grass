#include <cinttypes>
#include <gis/gis_fd.h>
#include "compress.h"

static int rewrite_raster(char *name, int uncompress,
                          RASTER_MAP_TYPE map_type, int quiet,
                          std::int64_t &oldsize, std::int64_t &newsize);

int
compress_raster(char *name, int uncompress, int quiet)
{
    struct Colors colr;
    struct History hist;
    struct Categories cats;
    struct Quant quant;
    int colr_ok;
    int hist_ok;
    int cats_ok;
    int quant_ok = -1;
    std::int64_t oldsize, newsize;
    RASTER_MAP_TYPE map_type;
    char rname[256], rmapset[256];

    if (G_find_cell (name, G_mapset()) == NULL)
    {
	fprintf (stdout,"[%s] not found\n", name);
	return 1;
    }
    if (G_is_reclass (name, G_mapset(), rname, rmapset) > 0)
    {
	fprintf (stdout,"[%s] is a reclass file of map <%s> in mapset <%s> - can't %scompress\n", name, rname, rmapset, uncompress?"un":"");
	return 1;
    }

    map_type = G_raster_map_type(name, G_mapset());

    G_suppress_warnings(1);
    colr_ok = G_read_colors (name, G_mapset(), &colr) > 0;
    hist_ok = G_read_history (name, G_mapset(), &hist) >= 0;
    cats_ok = G_read_cats (name, G_mapset(), &cats) >= 0;

    if(map_type != CELL_TYPE)
    {
       G_quant_init(&quant);
       quant_ok = G_read_quant(name, G_mapset(), &quant);
    }
    G_suppress_warnings(0);

    if (rewrite_raster(name, uncompress, map_type, quiet, oldsize, newsize)) {
        if (colr_ok)
            G_free_colors(&colr);
        if (cats_ok)
            G_free_cats(&cats);
        if (map_type != CELL_TYPE)
            G_quant_free(&quant);
        return 1;
    }

    if (colr_ok)
    {
	G_write_colors (name, G_mapset(), &colr);
	G_free_colors (&colr);
    }
    if (hist_ok)
	G_write_history (name, &hist);
    if (cats_ok)
    {
	cats.num = G_number_of_cats (name, G_mapset());
	G_write_cats (name, &cats);
	G_free_cats (&cats);
    }
    if (map_type != CELL_TYPE) {
        if (quant_ok > 0)
            G_write_quant(name, G_mapset(), &quant);
        G_quant_free(&quant);
    }
    std::int64_t diff = newsize - oldsize;
    fprintf (stdout,"DONE: %scompressed file is ", uncompress?"un":"");
    if (diff < 0)
    {
	diff = -diff;
	fprintf (stdout,"%" PRId64 " byte%s smaller\n", diff, diff==1?"":"s");
    }
    else if (diff > 0)
    {
	fprintf (stdout,"%" PRId64 " byte%s bigger\n", diff, diff==1?"":"s");
    }
    else
    {
	fprintf (stdout,"same size\n");
    }
    return 0;
}

static int rewrite_raster(char *name, int uncompress,
                          RASTER_MAP_TYPE map_type, int quiet,
                          std::int64_t &oldsize, std::int64_t &newsize)
{
    struct Cell_head cellhd ;
    int output, input, nrows, row;
    void *rast;

    if (G_get_cellhd (name, G_mapset(), &cellhd) < 0)
    {
	G_warning("%s: Problem reading cell header for [%s]", G_program_name(), name);
	return 1;
    }


/* check if already compressed/decompressed */
    if (uncompress && cellhd.compressed == 0)
    {
	fprintf (stdout,"[%s] already uncompressed\n", name);
	return 1;
    }
    else if (!uncompress && cellhd.compressed > 0)
    {
	fprintf (stdout,"[%s] already compressed\n", name);
	return 1;
    }

    fprintf (stdout,"\n%sCOMPRESS [%s]\n\n", uncompress?"UN":"", name);

    G_set_window (&cellhd);

    input = G_open_cell_old (name, G_mapset());
    if (input < 0)
	return 1;

    if (uncompress)
    {
        if(map_type == CELL_TYPE)
	{
           G_set_cell_format (cellhd.format);
	   output = G_open_cell_new_uncompressed (name);
	}
        else
        {
           G_set_fp_type(map_type);
	   output = G_open_fp_cell_new_uncompressed (name);
        }
    }
    else
	output = G_open_raster_new(name, map_type);

    if (output < 0) {
        G_close_cell(input);
        return 1;
    }
    nrows = G_window_rows();
    rast = G_allocate_raster_buf(map_type);

    oldsize = gis_fd_seek(input, 0, SEEK_END);

    /* the null file is written automatically */
    for (row = 0; row < nrows; row++)
    {
       if (!quiet)
           G_percent (row, nrows, 2);
       if (G_get_raster_row_nomask (input, rast, row, map_type) < 0)
           break;
       if (G_put_raster_row (output, rast, map_type) < 0)
           break;
    }
    G_free (rast);
    G_close_cell (input);
    if (row < nrows)
    {
	G_unopen_cell (output);
	return 1;
    }
    if (G_close_cell(output) < 0)
        return 1;
    input = G_open_cell_old(name, G_mapset());
    if (input < 0)
        return 1;
    newsize = gis_fd_seek(input, 0, SEEK_END);
    G_close_cell(input);
    return 0;
}
