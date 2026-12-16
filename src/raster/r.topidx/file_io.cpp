#include <stdlib.h>
#include "gis.h"
#include "local_proto.h"


void
getcells(void)
{
    const int fd = G_open_cell_old(iname, mapset);
    if (fd < 0)
        G_fatal_error("Could not read elevation raster %s", iname);

    cell = static_cast<DCELL **>(G_calloc(cellhd.rows, sizeof(DCELL *)));
    atb = static_cast<DCELL **>(G_calloc(cellhd.rows, sizeof(DCELL *)));
    a = static_cast<DCELL **>(G_calloc(cellhd.rows, sizeof(DCELL *)));

    fprintf(stderr, "Reading elevation map:");
    for (int row = 0; row < cellhd.rows; ++row) {
        G_percent(row, cellhd.rows, 2);
        cell[row] = static_cast<DCELL *>(G_calloc(cellhd.cols, sizeof(DCELL)));
        atb[row] = static_cast<DCELL *>(G_calloc(cellhd.cols, sizeof(DCELL)));
        a[row] = static_cast<DCELL *>(G_calloc(cellhd.cols, sizeof(DCELL)));
        if (G_get_d_raster_row(fd, cell[row], row) < 0) {
            G_close_cell(fd);
            G_fatal_error("Could not read row %d of elevation raster %s", row, iname);
        }
    }
    G_percent(cellhd.rows, cellhd.rows, 2);
    G_close_cell(fd);
}


void
putcells(void)
{
	int	fd,i;

	if((fd = G_open_raster_new(oname,DCELL_TYPE)) < 0){
		fprintf(stderr,"\n* %s - could not write *\n",oname);
		exit(1);
	}

	fprintf(stderr,"Writing topographic index map:");
	for(i=0;i<cellhd.rows;i++){
		G_percent(i,cellhd.rows,2);
		if (G_put_d_raster_row(fd, atb[i]) < 0) {
			G_unopen_cell(fd);
			G_fatal_error("Could not write row %d of topographic index %s", i, oname);
		}
	}
	G_percent(i,cellhd.rows,2);
	G_close_cell(fd);
}
