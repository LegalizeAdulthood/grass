#ifndef GRASS_DBMI_DRIVER_PROTOTYPES_H
#define GRASS_DBMI_DRIVER_PROTOTYPES_H

#include "dbmi.h"

#ifdef __cplusplus
extern "C" {
#endif

int   db_driver_add_column(dbString *tableName, dbColumn *column);
int   db_driver_bind_update(dbCursor *cursor);
int   db_driver_close_cursor(dbCursor *cursor);
int   db_driver_close_database(void);
int   db_driver_create_database(dbHandle *handle);
int   db_driver_create_index(dbIndex *index);
int   db_driver_create_table(dbTable *table);
int   db_driver_delete(dbCursor *cursor);
int   db_driver_delete_database(dbHandle *handle);
int   db_driver_describe_table(dbString *name, dbTable **table);
int   db_driver_drop_column(dbString *tableName, dbString *columnName);
int   db_driver_drop_index(dbString *name);
int   db_driver_drop_table(dbString *name);
int   db_driver_execute_immediate(dbString *SQLstatement);
int   db_driver_fetch(dbCursor *cursor, int position, int *more);
int   db_driver_find_database(dbHandle *handle, int *found);
int   db_driver_finish(void);
int   db_driver_init(int argc, char *argv []);
int   db_driver_insert(dbCursor *cursor);
int   db_driver_list_databases(dbString *path, int npaths, dbHandle **handles, int *num);
int   db_driver_list_indexes(dbString *tableName, dbIndex **indexes, int *count);
int   db_driver_list_tables(dbString **names, int *count, int system);
int   db_driver_open_database(dbHandle *handle);
int   db_driver_open_insert_cursor(dbCursor *cursor);
int   db_driver_open_select_cursor(dbString *select, dbCursor *cursor, int mode);
int   db_driver_open_update_cursor(dbString *name, dbString *select, dbCursor *cursor, int mode);
int   db_driver_update(dbCursor *cursor);

#ifdef __cplusplus
}
#endif

#endif
