#include <algorithm>
#include <vector>
#include "gis.h"
#include "local_proto.h"

static void check_overwrite(const std::vector<std::streamoff> &cells);

int write_temp (std::fstream &temporary, struct Cell_head *window,
    double east, double north, int quad_size, void *rast,
    RASTER_MAP_TYPE map_type)
{
    int row;
    int col;
    int startrow, endrow;
    int startcol, endcol;

    row = (int) G_northing_to_row (north, window);
    col = (int) G_easting_to_col (east, window);
    startcol = col - quad_size ;
    endcol   = col + quad_size ;
    if (startcol < 0)
	startcol = 0;
    if (endcol >= window->cols)
        endcol = window->cols - 1;

    if (endcol < startcol)
	return 0;

    startrow = row - quad_size ;
    endrow   = row + quad_size ;
    if (startrow < 0)
	startrow = 0;
    if (endrow >= window->rows)
        endrow = window->rows - 1;

    if (endrow < startrow)
	return 0;

    /* Add check for overwriting cells */
    std::vector<std::streamoff> cells_written;
    cells_written.reserve(static_cast<size_t>(endrow - startrow + 1) * (endcol - startcol + 1));

    for (row = startrow; row <= endrow; row++)
        for (col = startcol; col <= endcol; col++)
        {
            const std::streamoff offset =
                (static_cast<std::streamoff>(row) * window->cols + col) * G_raster_size(map_type);
            temporary.seekp(offset);
            /* For overwrite check */
            cells_written.push_back(offset);
            if (!temporary.write(static_cast<const char *>(rast), G_raster_size(map_type)))
                G_fatal_error("error while writing to temp file (disk full?)");
        }

    check_overwrite(cells_written);
    return 0;
}

int close_temp (std::fstream &temporary, char *name, char *temp_name,
   int nrows, int ncols, RASTER_MAP_TYPE map_type)
{
   int row, rast_fd;
   void *rast;

   if ((rast_fd = G_open_raster_new (name, map_type)) < 0)
   {
       fprintf(stderr, "\ncan't create raster file <%s>\n", name);
       exit(1);
   }
   rast = G_allocate_raster_buf(map_type);

   temporary.flush();
   temporary.seekg(0);
   const std::streamsize row_size = static_cast<std::streamsize>(ncols) * G_raster_size(map_type);
   for (row = 0; row < nrows; row++)
   {
       if (!temporary.read(static_cast<char *>(rast), row_size))
           G_fatal_error("error while reading temp file");
       if (G_put_raster_row(rast_fd, rast, map_type) < 0)
           G_fatal_error("error while writing output raster");
   }
   temporary.close();
   remove(temp_name);
   G_free(rast);
   if (G_close_cell(rast_fd) < 0)
       G_fatal_error("error while closing output raster");

   return 0;
}



static void check_overwrite(const std::vector<std::streamoff> &cells)
{
    static std::vector<std::streamoff> all_cells;
    static bool warned = false;

    if (warned)
        return;

    /* Check the new values against our list */
    for (std::streamoff cell : cells)
        if (std::find(all_cells.begin(), all_cells.end(), cell) != all_cells.end())
        {
            G_warning("Writing same cells more than once (several sites falling into a cell)!\n"
                      "Consider changing your cell resolution or reducing the 'size' parameter.");
            warned = true;
            /* Free the saved offsets once the warning has been issued. */
            std::vector<std::streamoff>().swap(all_cells);
            return;
        }

    /* If we didn't find any, let's add to the list */
    all_cells.insert(all_cells.end(), cells.begin(), cells.end());
}

/* vim: set softtabstop=4 shiftwidth=4 expandtab: */
