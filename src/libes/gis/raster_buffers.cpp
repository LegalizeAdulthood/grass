#include "raster_state.h"

/*
 * allocate/enlarge the work data buffer needed by get_map_row and put_map_row()
 */
int G__reallocate_work_buf (int bytes_per_cell)
{
    int n;
    n = grass_window.cols * (bytes_per_cell + 1) + 1;
    if (n > G__.work_buf_size)
    {
        if (G__.work_buf_size <= 0)
            G__.work_buf = (unsigned char *) G_malloc (n);
        else
            G__.work_buf = (unsigned char *) G_realloc((char *) G__.work_buf,n);
        G__.work_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the null data buffer needed by get_map_row()
 * and for conversion in put_row
 */
int G__reallocate_null_buf (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(char);
    if (n > G__.null_buf_size)
    {
        if (G__.null_buf_size <= 0)
            G__.null_buf = (char *) G_malloc (n);
        else
            G__.null_buf = (char *) G_realloc(G__.null_buf,n);
        G__.null_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the mask buffer needed by get_map_row()
 */
int G__reallocate_mask_buf (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(CELL);
    if (n > G__.mask_buf_size)
    {
        if (G__.mask_buf_size <= 0)
            G__.mask_buf = (CELL *) G_malloc (n);
        else
            G__.mask_buf = (CELL *) G_realloc((char *) G__.mask_buf,n);
        G__.mask_buf_size  = n;
    }

    return 0;
}

/*
 * allocate/enlarge the temporary buffer needed by G_get_raster_row[_nomask]
 */
int G__reallocate_temp_buf (void)
{
    int n;
    n = (grass_window.cols + 1) * sizeof(CELL);
    if (n > G__.temp_buf_size)
    {
        if (G__.temp_buf_size <= 0)
            G__.temp_buf = (CELL *) G_malloc (n);
        else
            G__.temp_buf = (CELL *) G_realloc((char *) G__.temp_buf,n);
        G__.temp_buf_size  = n;
    }

    return 0;
}
