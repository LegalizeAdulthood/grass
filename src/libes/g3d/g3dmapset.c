#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

void
G3d_makeMapsetMapDirectory (mapName)

     char *mapName;

{
  char buf[200];

  sprintf(buf, "%s/%s", G3D_DIRECTORY, mapName);
  G_make_mapset_element (buf);
}

