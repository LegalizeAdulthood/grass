#include <stdio.h>
#include "global.h"
#include <algorithm>
#include <vector>

int do_recode (void)
{
   struct Cell_head window, cellhd;
   struct History hist ;

/* set the window from the header for the input file */
   if (align_wind)
   {
	G_get_window (&window);
	if (G_get_cellhd (name, mapset, &cellhd) >= 0)
	{
	    G_align_window (&window, &cellhd);
	    G_set_window (&window);
	}
   }

   G_get_set_window (&window);

   const int nrows = G_window_rows();
   const int ncols = G_window_cols();

   /* Open the input file for reading. */
   const int input = G_open_cell_old(name, mapset);
   if (input < 0)
       G_fatal_error("Can't open input map");
   const int output = G_open_raster_new(result, out_type);
   if (output < 0)
       G_fatal_error("Can't open output map");

   std::vector<DCELL> row_data(ncols);
   fprintf(stderr, "percent complete: ");
   for (int row = 0; row < nrows; ++row) {
       G_percent(row, nrows, 2);
       if (G_get_d_raster_row(input, row_data.data(), row) < 0) {
           G_unopen_cell(output);
           G_fatal_error("Can't read input raster row %d", row + 1);
       }
       G_fpreclass_perform_dd(&rcl_struct, row_data.data(), row_data.data(), ncols);
       if (G_put_d_raster_row(output, row_data.data()) < 0) {
           G_unopen_cell(output);
           G_fatal_error("Can't write output raster row %d", row + 1);
       }
   }
   G_percent(nrows, nrows, 2);
   G_close_cell(input);
   if (G_close_cell(output) < 0)
       G_fatal_error("Can't close output map");
   if (title)
       G_put_cell_title(result, title);

   /* Write the history file. If the rules exceed its capacity, use the
      final history line for an ellipsis. */
   char raster_element[] = "raster";
   G_short_history(result, raster_element, &hist);
   snprintf(hist.edhist[0], sizeof(hist.edhist[0]), "recode of raster file %s", name);
   const int limit = nrules >= MAXEDLINES ? MAXEDLINES - 2 : nrules;
   for (int index = 0; index < limit; ++index)
       snprintf(hist.edhist[index + 1], sizeof(hist.edhist[index + 1]), "%s", rules[index]);
   hist.edlinecnt = limit + 1;
   if (limit < nrules) {
       snprintf(hist.edhist[hist.edlinecnt], sizeof(hist.edhist[0]), "...");
       ++hist.edlinecnt;
   }
   snprintf(hist.datsrc_1, sizeof(hist.datsrc_1), "raster file %s", name);
   G_write_history(result, &hist);
   return 0;
}
