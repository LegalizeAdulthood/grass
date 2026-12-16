#include <string>
#include <vector>
#include "gis.h"
#ifdef MAIN
  struct Quant quant_struct;
  CELL old_min, old_max;
  DCELL old_dmin, old_dmax;
  std::vector<std::string> name;  /* input map names */
  std::vector<std::string> mapset;  /* input mapsets */
#else
  extern struct Quant quant_struct;
  extern CELL old_min, old_max;
  extern DCELL old_dmin, old_dmax;
  extern std::vector<std::string> name;  /* input map names */
  extern std::vector<std::string> mapset;  /* input mapsets */
#endif
/* read_rules.c */
int read_range(void);
int report_range(void);
int read_rules(void);
