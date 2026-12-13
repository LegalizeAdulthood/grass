/* bind.c */
SQLTRCD bind_int_for_fetch(SQLTCUR cursor, int bindcol, int *x, SQLTFSC *fc);
SQLTRCD bind_string_for_fetch(SQLTCUR cursor, int bindcol, char *string, int size, SQLTFSC *fc);
int bind_for_fetch_failure(SQLTRCD rcd);
SQLTRCD bind_column_for_insert(SQLTCUR cursor, int bindvar, dbColumn *column);
SQLTRCD bind_column_for_update(SQLTCUR cursor, int bindvar, dbColumn *column);

/* case.c */
void string_to_lowercase(char *s);
void string_to_uppercase(char *s);
void char_to_lowercase(char *s);
void char_to_uppercase(char *s);

/* closecur.c */
int db_driver_close_cursor(dbCursor *dbc);

/* closedb.c */
int db_driver_close_database(void);
void close_database(void);
void disconnect_from_database(SQLTCUR *cur);

/* column.c */
int db_driver_add_column(dbString *tableName, dbColumn *column);
int db_driver_drop_column(dbString *tableName, dbString *columnName);
int build_column_type_info(dbColumn *column, dbString *cmd);
int build_column_list(void *object, dbString *list, int ncols, char *(*colname)());
int list_columns(char *tableName, dbString **tlist, int *tcount);

/* compilecur.c */
int compile_cursor(mycursor *c, dbString *stmt, dbCursor *dbc);

/* createdb.c */
int db_driver_create_database(dbHandle *handle);

/* current_dt.c */
int current_datetime(char *dt, SQLTNML *len);

/* dbname.c */
void decompose_database_name(char *fullname, char *dbname, char *username, char *passwd);
void make_database_name(char *fullname, char *name);
int get_default_database(char *dbname);
void get_database_user(char *user);

/* defaults.c */
void get_table_default_values(dbTable *table);
int column_has_default(char *tbname, char *tbcreator, char *colname);
void set_column_default(dbColumn *column);

/* delete.c */
int db_driver_delete(dbCursor *dbc);

/* deletedb.c */
int db_driver_delete_database(dbHandle *handle);

/* describe.c */
int db_driver_describe_table(dbString *table_name, dbTable **table);
int describe_table(char *tableName, dbTable **table);
int describe(SQLTCUR cursor, dbTable **table);
int describe_column(SQLTCUR cursor, dbColumn *column, int col);

/* die.c */
int die(void);

/* error.c */
void report_error(SQLTRCD rcd, char *err);
void report_error_with_carot(SQLTCUR cur, SQLTRCD rcd, char *text);

/* execute.c */
int db_driver_execute_immediate(dbString *sql_statement);
int execute_immediate(dbString *sql_statement);

/* fetch.c */
int db_driver_fetch(dbCursor *dbc, int position, int *more);
int fetch_eof(int rcd);
int fetch_error(int rcd);
int is_datetime(dbColumn *column);
int convert_datetime(dbColumn *column);
SQLTRCD fetch(SQLTCUR cursor, int *eof);

/* finddb.c */
int db_driver_find_database(dbHandle *handle, int *found);

/* finish.c */
int db_driver_finish(void);

/* index.c */
int db_driver_create_index(dbIndex *index);
int db_driver_drop_index(dbString *name);
int create_index(dbIndex *index);
int drop_index(char *name);
char *get_index_name(dbIndex *index);
char *make_index_name(void);

/* init.c */
int db_driver_init(int argc, char *argv []);

/* insert.c */
int db_driver_open_insert_cursor(dbCursor *dbc);
int compile_insert_cursor(mycursor *c, dbCursor *dbc);
int db_driver_insert(dbCursor *dbc);

/* isnull.c */
int is_null_value(SQLTFSC fc);

/* listdb.c */
int db_driver_list_databases(dbString *dbpath, int npaths, dbHandle **dblist, int *dbcount);
int list_dbnames(char *server, dbHandle *list, int *count);

/* listidx.c */
int db_driver_list_indexes(dbString *tableName, dbIndex **list, int *count);
int list_indexes(char *tableName, dbIndex **idxlist, int *idxcount);

/* listtab.c */
int db_driver_list_tables(dbString **tlist, int *tcount, int system);

/* main.c */
int main(int argc, char *argv []);

/* mycursor.c */
mycursor *alloc_mycursor(void);
void free_mycursor(mycursor *c);
mycursor *open_mycursor(void);
int open_mycursor_update_cursor(mycursor *c);
void close_mycursor(mycursor *c);

/* opendb.c */
int db_driver_open_database(dbHandle *handle);
int open_database(char *name, SQLTCUR *cursor);
int database_is_open(void);
int check_for_open_database(void);

/* passwd.c */
void get_database_password(char *dbname, char *username, char *passwd);
void get_server_password(char *server, char *passwd);

/* privs.c */
void get_table_privs(dbTable *table);
void grant_all_table_privs(dbTable *table);
void deny_all_table_privs(dbTable *table);
int user_is_dba(char *user);

/* quotes.c */
void dup_single_quotes(char *src, char *dst);

/* remarks.c */
int add_remarks_to_table(char *tableName, char *remarks);
int add_remarks_to_column(char *tableName, char *columnName, char *remarks);
char *get_remarks_for_table(char *tableName);
char *get_remarks_for_column(char *tableName, char *columnName);

/* select.c */
int db_driver_open_select_cursor(dbString *select_string, dbCursor *dbc, int mode);

/* server.c */
int connect_to_server(char *server, SQLTSVH *server_handle);
void disconnect_from_server(SQLTSVH *svh);
char *get_server_name_from_list(int n, dbString *list, int count);
void decompose_server_name(char *fullname, char *server, char *passwd);

/* sqlbase.c */
char *get_sqlbase_directory(void);
char *get_sqlbase_server(void);
int chdir_sqlbase(void);

/* strcmp.c */
int nocase_strcmp(char *a, char *b);

/* table.c */
int db_driver_create_table(dbTable *table);
int db_driver_drop_table(dbString *name);

/* tbname.c */
void decompose_tablename(char *string, char *creator, char *name);
void compose_tablename(char *string, char *creator, char *name);

/* update.c */
int db_driver_open_update_cursor(dbString *table_name, dbString *select_string, dbCursor *dbc, int mode);
int db_driver_bind_update(dbCursor *dbc);
int db_driver_update(dbCursor *dbc);

/* view.c */
int is_view(char *name);

/* whoami.c */
char *whoami(void);
