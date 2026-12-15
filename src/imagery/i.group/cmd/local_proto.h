/* main.cpp */
int main(int argc, char *argv[]);
int remove_group_files(char *group, char **rasters, int count);
int remove_subgroup_files(char *group, char *subgroup, char **rasters, int count);
int add_or_update_group(char *group, char **rasters, int count);
int add_or_update_subgroup(char *group, char *subgroup, char **rasters, int count);
