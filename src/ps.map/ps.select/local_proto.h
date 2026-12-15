#include <filesystem>
#include <string>

/* devices.c */
std::filesystem::path ps_devices(const char *name);
/* get.c */
char *get_current_painter(void);
/* list.c */
int list_painters(void);
std::string ls_painters(void);
/* select.c */
int select_painter(char *name, int quiet);
/* show.c */
int show_current_painter(void);
