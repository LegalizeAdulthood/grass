#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"
#include <stdio.h>

/* NAME: db_driver_create_table
 * INPUT:
 * OUTPUT:
 * PROCESSING: issue a CREATE TABLE tableName (column data_type [ DEFAULT
 *   {NULL | CURRENT | USER} ] [ NOT NULL ], ... ) via EXECUTE IMMEDIATE
 */
/*db_driver_create_table (table)
dbTable *table;
{
  dbString cmd;
  $char *sqlcmd;
  dbColumn *col;
  dbValue *defaultValue;
  int i;

  db_init_string(&cmd);
  db_append_string(&cmd, "CREATE TABLE ");
  db_append_string(&cmd, db_get_table_name(table));
  db_append_string(&cmd, " (");
  for (i = 0; i < db_get_table_number_of_columns(table); i++) {
    if (i) db_append_string(&cmd,",");
    col = db_get_table_column(table, i);
    db_append_string(&cmd, db_get_column_name(col));
    db_append_string(&cmd, " ");
    build_column_type_name(col, &cmd);
    build_column_default(col, &cmd);
    if (!db_test_column_null_allowed(col)) {
      db_append_string(&cmd, " NOT NULL ");
    }
  }
  db_append_string(&cmd, ")");

  sqlcmd = db_get_string(&cmd);
  $EXECUTE IMMEDIATE $sqlcmd;
  db_free_string(&cmd);
  if (sql_error(NULL)) {
    return DB_FAILED;
  }
  return DB_OK;
}*/

/*
build_column_type_name(col, cmd)
dbColumn *col;
dbString *cmd;
{
  int sql_type;
  char buf[50];

  sql_type = db_get_column_sqltype(col);
  db_append_string(cmd, db_sqltype_name(sql_type));
*/
  /* append the (precision, scale) or (length) if necessary */
/*  switch (sql_type) {
    case DB_SQL_TYPE_CHARACTER:
	sprintf(buf, "(%d)", db_get_column_length(col));
	db_append_string(cmd, buf);
	break;
    case DB_SQL_TYPE_DECIMAL:
    case DB_SQL_TYPE_NUMERIC:
	sprintf(buf, "(%d,%d)", db_get_column_precision(col),
	db_get_column_scale(col));
	db_append_string(cmd, buf);
	break;
    default: break;
  }
}
*/
/*
build_column_default(col, cmd)
dbColumn *col;
dbString *cmd;
{
  dbString defaultString;

  if(db_test_column_has_default_value(col)) {
    db_append_string(cmd, " DEFAULT ");
    db_init_string(&defaultString);
    db_convert_column_default_value_to_string(col, &defaultString);
    if (db_get_column_sqltype(col) == DB_SQL_TYPE_CHARACTER)
      db_append_string(cmd, "\"");
    db_append_string(cmd, db_get_string(&defaultString));
    if (db_get_column_sqltype(col) == DB_SQL_TYPE_CHARACTER)
      db_append_string(cmd, "\"");
    db_free_string(&defaultString);
    db_append_string(cmd, " ");
  }
}*/

int db_driver_drop_table(dbString *name)
{
    /* allocate cursor */
    cursor *c = alloc_cursor();
    if (!c)
        return DB_FAILED;

    char *table = db_get_string(name);
    SQLRETURN result = SQLTables(c->stmt, nullptr, 0, nullptr, 0,
                                 reinterpret_cast<SQLCHAR *>(table), SQL_NTS, nullptr, 0);
    if (!SQL_SUCCEEDED(result))
    {
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLTables()");
        free_cursor(c);
        return DB_FAILED;
    }

    /* Read the matching table or view from the catalog rows. */
    std::string found;
    std::string type;
    SQLLEN length = 0;
    while (SQL_SUCCEEDED(result = SQLFetch(c->stmt)))
    {
        if (read_text(c->stmt, 3, found, length) != DB_OK)
            break;
        if (found != table)
            continue;
        if (read_text(c->stmt, 4, type, length) != DB_OK)
            type.clear();
        break;
    }

    if (type.empty())
    {
        if (result == SQL_NO_DATA)
            report_error((std::string("Table ") + table + " doesn't exist").c_str());
        else
            report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLTables()");
        free_cursor(c);
        return DB_FAILED;
    }
    if (type != "TABLE" && type != "VIEW")
    {
        report_error((std::string("Table ") + table + " isn't 'TABLE' or 'VIEW' but " + type).c_str());
        free_cursor(c);
        return DB_FAILED;
    }

    SQLCloseCursor(c->stmt);
    std::string sql = "DROP " + type + " " + table;
    result = SQLExecDirect(c->stmt, reinterpret_cast<SQLCHAR *>(sql.data()), SQL_NTS);
    if (!SQL_SUCCEEDED(result))
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLExecDirect()", sql.c_str());
    free_cursor(c);
    return SQL_SUCCEEDED(result) ? DB_OK : DB_FAILED;
}
