#include "kappa.h"
#include <string>

char *maskinfo(void)
{
  char mask[] = "MASK";
  char *mapset = G_find_cell(mask, G_mapset());
  if (!mapset)
    return G_store("none");
  struct Reclass reclass;
  if (G_get_reclass(mask, mapset, &reclass) <= 0) {
    std::string name = std::string("MASK in ") + mapset;
    G_free(mapset);
    return G_store(name.c_str());
  }
  G_free(mapset);

  std::string result = std::string(reclass.name) + " in " + reclass.mapset;
  bool first = true;
  for (int index = 0; index < reclass.num; ) {
    if (!reclass.table[index]) {
      ++index;
      continue;
    }
    if (first) {
      first = false;
      result += ", categories";
    }
    const int start = index++;
    while (index < reclass.num && reclass.table[index])
      ++index;
    result += ' ' + std::to_string(static_cast<long>(reclass.min) + start);
    if (index > start + 1)
      result += '-' + std::to_string(static_cast<long>(reclass.min) + index - 1);
  }
  G_free_reclass(&reclass);
  return G_store(result.c_str());
}
