#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

#include "gis.h"
#include "dbmi.h"
#include "proto.h"
#include "run_command.h"

int disp_attr(dbDriver *driver, const char *table_name, const char *key, int key_value)
{
    dbCursor cursor;
    dbString value_text;
    db_init_string(&value_text);
    const std::string query = std::string("select * from ") + table_name +
        " where " + key + " = " + std::to_string(key_value);
    db_set_string(&value_text, query.c_str());
    const int opened = db_open_select_cursor(driver, &value_text, &cursor, DB_SEQUENTIAL);
    if (opened != DB_OK) {
        db_free_string(&value_text);
        return opened;
    }

    std::string key_field, fields;
    int more = 0;
    const int fetched = db_fetch(&cursor, DB_NEXT, &more);
    if (fetched == DB_OK && more) {
        dbTable *table = db_get_cursor_table(&cursor);
        const int count = db_get_table_number_of_columns(table);
        for (int index = 0; index < count; ++index) {
            dbColumn *column = db_get_table_column(table, index);
            const char *name = db_get_column_name(column);
            const int sql_type = db_get_column_sqltype(column);
            db_convert_value_to_string(db_get_column_value(column), sql_type, &value_text);
            std::string &text = strcmp(name, key) == 0 ? key_field : fields;
            text += name;
            text += '\n';
            switch (db_sqltype_to_Ctype(sql_type)) {
            case DB_C_TYPE_INT: text += "i\n"; break;
            case DB_C_TYPE_DOUBLE: text += "d\n"; break;
            case DB_C_TYPE_DATETIME: text += "t\n"; break;
            default: text += "s\n"; break;
            }
            text += db_get_string(&value_text);
            text += '\n';
        }
    }
    db_close_cursor(&cursor);
    db_free_string(&value_text);
    if (fetched != DB_OK || !more)
        return DB_FAILED;

    const char *configured = std::getenv("GRASS_WISH");
    const std::string wish = configured && *configured ? configured : "wish";
    const std::filesystem::path editor = std::filesystem::path(G_gisbase()) / "etc" / "db.attr";
    char *data_path = G_tempfile();
    std::ofstream data(data_path, std::ios::binary);
    data << table_name << '\n' << key_field << fields;
    data.close();
    int status = -1;
    if (data)
        status = run_command(wish, {wish, editor.string(), data_path});
    remove(data_path);
    G_free(data_path);
    if (status != 0) {
        G_warning("Cannot display database attributes through <%s>", wish.c_str());
        return DB_FAILED;
    }
    return DB_OK;
}
