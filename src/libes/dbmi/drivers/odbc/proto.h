#include <string>

/* error.c */
void report_error ( const char *err );

void report_odbc_error(SQLSMALLINT type, SQLHANDLE handle, const char *operation,
                       const char *statement = nullptr);

/* connect.c */
int open_environment(SQLHENV *environment);
int open_connection();
int close_connection();

/* cursor.c */
cursor * alloc_cursor ();
void free_cursor ( cursor *c );

int read_text(SQLHSTMT statement, SQLUSMALLINT column, std::string &text,
              SQLLEN &length);
/* describe.c*/
int describe_table(SQLHSTMT   stmt, dbTable **table);
