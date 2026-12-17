#include "all.h"

int   nrows,ncols;
int   GNUM,TNUM;
double w;
int   *con_vect, *con_link, *con_node;
int   nlinks,maxnodes;
int   NODES,LINKS,NUM,NUMBPTS,NUMTBL,TBNUM;
float *qlat;
char  *channel_file,*chn_link_map,*chn_node_map;
int   chn_link_fd,chn_node_fd;
CELL  *chn_link_tmp,*chn_node_tmp;
int   *lake_cat,*lake_cells;
double *lake_el, *qtolake;
