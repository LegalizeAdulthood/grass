#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string>
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

void
G3d_filename (char *path, const char *elementName, const char *mapName, char *mapset)
{
  char map[300];

  sprintf(map, "%s/%s", G3D_DIRECTORY, mapName);
  std::string element(elementName);
  G_file_name (path, map, element.data(), mapset);
}
