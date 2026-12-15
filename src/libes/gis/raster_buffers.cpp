#include <gis/implementation.h>
#include <gis/raster_state.h>

/*
 * allocate/enlarge the work data buffer needed by get_map_row and put_map_row()
 */
int G_reserve_work_buffer (int bytes_per_cell)
{
    int n;
    n = grass_window.cols * (bytes_per_cell + 1) + 1;
    if (n > gis_raster_state.work_buf_size)
    {
        if (gis_raster_state.work_buf_size <= 0)
            gis_raster_state.work_buf = (unsigned char *) G_malloc (n);
        else
            gis_raster_state.work_buf = (unsigned char *) G_realloc((char *) gis_raster_state.work_buf,n);
        gis_raster_state.work_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the null data buffer needed by get_map_row()
 * and for conversion in put_row
 */
int G_reserve_null_buffer (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(char);
    if (n > gis_raster_state.null_buf_size)
    {
        if (gis_raster_state.null_buf_size <= 0)
            gis_raster_state.null_buf = (char *) G_malloc (n);
        else
            gis_raster_state.null_buf = (char *) G_realloc(gis_raster_state.null_buf,n);
        gis_raster_state.null_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the mask buffer needed by get_map_row()
 */
int G_reserve_mask_buffer (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(CELL);
    if (n > gis_raster_state.mask_buf_size)
    {
        if (gis_raster_state.mask_buf_size <= 0)
            gis_raster_state.mask_buf = (CELL *) G_malloc (n);
        else
            gis_raster_state.mask_buf = (CELL *) G_realloc((char *) gis_raster_state.mask_buf,n);
        gis_raster_state.mask_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the temporary buffer needed by G_get_raster_row[_nomask]
 */
int G_reserve_temp_buffer (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(CELL);
    if (n > gis_raster_state.temp_buf_size)
    {
        if (gis_raster_state.temp_buf_size <= 0)
            gis_raster_state.temp_buf = (CELL *) G_malloc (n);
        else
            gis_raster_state.temp_buf = (CELL *) G_realloc((char *) gis_raster_state.temp_buf,n);
        gis_raster_state.temp_buf_size  = n;
    }

    return 0;
}
