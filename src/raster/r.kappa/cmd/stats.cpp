#include "kappa.h"
#include "run_command.h"
#include <filesystem>
#include <string>

void stats(const char *executable)
{
  char *path = G_tempfile();
  const std::filesystem::path directory = std::filesystem::path(executable).parent_path();
  const std::string program = (directory / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
  char *reference = G_fully_qualified_name(layers[0].name, layers[0].mapset);
  char *classification = G_fully_qualified_name(layers[1].name, layers[1].mapset);
  const std::string input = std::string("input=") + reference + ',' + classification;
  G_free(reference);
  G_free(classification);
  if (run_command(program, {program, verbose ? "-cin" : "-cinq",
                           "fs=:", input, std::string("output=") + path}) != 0) {
    std::remove(path);
    G_fatal_error("Unable to run r.stats");
  }

  FILE *source = fopen(path, "r");
  if (!source)
    G_fatal_error("Unable to open r.stats output");
  char line[256];
  while (G_getl(line, sizeof(line), source)) {
    long ref, result, count;
    if (sscanf(line, "%ld:%ld:%ld", &ref, &result, &count) != 3) {
      fclose(source);
      std::remove(path);
      G_fatal_error("Invalid r.stats output");
    }
    const int index = nstats++;
    Gstats = static_cast<GSTATS *>(G_realloc(Gstats, nstats * sizeof(GSTATS)));
    Gstats[index].cats = static_cast<long *>(G_malloc(nlayers * sizeof(long)));
    Gstats[index].cats[0] = ref;
    Gstats[index].cats[1] = result;
    Gstats[index].count = count;
  }
  const bool complete = !ferror(source);
  fclose(source);
  std::remove(path);
  G_free(path);
  if (!complete || nstats == 0)
    G_fatal_error("No complete pairs of cells for accuracy assessment");
}
