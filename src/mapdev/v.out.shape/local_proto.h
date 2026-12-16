int extract_lines(SHPObject **shape, struct Map_info *map, int *indices,
                  int *count, int current_index, int line_type);
int extract_points(SHPObject **shape, struct Map_info *map, int *indices,
                   int *count, int current_index);
int extract_ring(SHPObject **shape, struct Map_info *map, int *indices,
                 int *count, int current_index, int all_areas);
int load_dbf_from_fieldD(DBFHandle dbf, fieldDescriptor *fields, int count);
int load_dbf_from_table(DBFHandle dbf, fieldDescriptor *fields,
                        char *table_name, char *key);
void set_logfile(const char *filename);
const char *get_logfile();
