#include <stdio.h>
#include <gis/raster_state.h>
#include "glocale.h"
int G_dump(int fd)
{
    if (fd < 0 || fd >= MAXFILES || gis_raster_state.fileinfo[fd].open_mode <= 0)
        return -1;
    fprintf(stderr,"G_dump: memory allocated to gis_raster_state\n");
    fprintf(stderr,_("Size of cell in fp maps = %d\n"), gis_raster_state.fp_nbytes);
    fprintf(stderr,_("type for writing floating maps = %d\n"), gis_raster_state.fp_type);
    fprintf(stderr,_("current window = %p\n"),static_cast<void *>(&grass_window));
    fprintf(stderr,_("Flag: window set? %d\n"),grass_window_set);
    fprintf(stderr,_("File descriptor for automatic mask %d\n"), gis_raster_state.mask_fd);
    fprintf(stderr,_("Flag denoting automatic masking %d\n"),gis_raster_state.auto_mask);
    fprintf(stderr,_("CELL mask buffer %p\n"),static_cast<void *>(gis_raster_state.mask_buf));
    fprintf(stderr,_("buffer for reading null rows %p\n"),static_cast<void *>(gis_raster_state.null_buf));
    fprintf(stderr,_("Pre/post compressed data buffer %p\n"),static_cast<void *>(gis_raster_state.compressed_buf));
    fprintf(stderr,_("sizeof compressed_buf %d\n"),gis_raster_state.compressed_buf_size);
    fprintf(stderr,_("work data buffer %p\n"), static_cast<void *>(gis_raster_state.work_buf));
    fprintf(stderr,_("sizeof work_buf %d\n"), gis_raster_state.work_buf_size);
    fprintf(stderr,_("sizeof null_buf %d\n"), gis_raster_state.null_buf_size);
    fprintf(stderr,_("sizeof mask_buf %d\n"), gis_raster_state.mask_buf_size);
    fprintf(stderr,_("Histogram request %d\n"),gis_raster_state.want_histogram);

    fprintf(stderr,_("G_dump: file #%d\n"), fd);
        fprintf(stderr,_("open mode = %d\n"),gis_raster_state.fileinfo[fd].open_mode);
        fprintf(stderr,_("Cell header %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].cellhd));
        fprintf(stderr,_("Table reclass %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].reclass));
	fprintf(stderr,_("Cell stats %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].statf));
	fprintf(stderr,_("Range structure %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].range));
	fprintf(stderr,_("float Range structure %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].fp_range));
	fprintf(stderr,_("want histogram?  %d\n"),gis_raster_state.fileinfo[fd].want_histogram);
        fprintf(stderr,_("Automatic reclass flag %d\n"),gis_raster_state.fileinfo[fd].reclass_flag);
        fprintf(stderr,_("File row addresses %p\n"),static_cast<void *>(gis_raster_state.fileinfo[fd].row_ptr));
        fprintf(stderr,_("Data to window col mapping %p\n"),static_cast<void *>(gis_raster_state.fileinfo[fd].col_map));
	fprintf(stderr,_("Data to window row constants %f,%f\n"),gis_raster_state.fileinfo[fd].C1,gis_raster_state.fileinfo[fd].C2);
        fprintf(stderr,_("Current data row in memory %d\n"),gis_raster_state.fileinfo[fd].cur_row);
        fprintf(stderr,_("Current null row in memory %d\n"),gis_raster_state.fileinfo[fd].null_cur_row);
	fprintf(stderr,_("nbytes per cell for current row %d\n"),gis_raster_state.fileinfo[fd].cur_nbytes);
        fprintf(stderr,_("Decompressed data buffer %p\n"),static_cast<void *>(gis_raster_state.fileinfo[fd].data));
        fprintf(stderr,_("bytes per cell %d\n"),gis_raster_state.fileinfo[fd].nbytes);
        fprintf(stderr,_("type: int, float or double map %d\n"),gis_raster_state.fileinfo[fd].map_type);
       fprintf(stderr,_("Temporary name for NEW files %s\n"),gis_raster_state.fileinfo[fd].open_mode == OPEN_OLD ? "" : gis_raster_state.fileinfo[fd].temp_name);
        fprintf(stderr,_("Temporary name for NEW NULL files %s\n"),gis_raster_state.fileinfo[fd].open_mode == OPEN_OLD ? "" : gis_raster_state.fileinfo[fd].null_temp_name);
	fprintf(stderr,_("for existing raster maps %d\n"),gis_raster_state.fileinfo[fd].null_file_exists);
        fprintf(stderr,_("Name of open file %s\n"),gis_raster_state.fileinfo[fd].name);
        fprintf(stderr,_("Mapset of open file %s\n"),gis_raster_state.fileinfo[fd].mapset);
        fprintf(stderr,_("io error warning given %d\n"),gis_raster_state.fileinfo[fd].io_error);
        fprintf(stderr,_("xdr stream for reading fp %p\n"),static_cast<void *>(&gis_raster_state.fileinfo[fd].xdrstream));
        fprintf(stderr,_("NULL_ROWS array[%d] = %p\n"),NULL_ROWS_INMEM,static_cast<void *>(gis_raster_state.fileinfo[fd].NULL_ROWS));
        fprintf(stderr,_("data buffer for reading null rows %p\n"),static_cast<void *>(gis_raster_state.fileinfo[fd].null_work_buf));
        fprintf(stderr,_("Minimum row null row number in memory %d\n"),gis_raster_state.fileinfo[fd].min_null_row);
        fprintf(stderr,"Quant ptr = %p\n",static_cast<void *>(&gis_raster_state.fileinfo[fd].quant));
	fprintf(stderr,"G_dump: end\n");

    return 0;
}
