/******************************************************************************
 * dbmi.c [v.out.shape]
 * Routines to transfer table records from database to dbf files
 * associated with shapefile export.

 * @Copyright Radim Blazek
 * 1st. Dec. 2001

 * This file is part of GRASS GIS. It is free software. You can
 * redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option)
 * any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 ******************************************************************************/

#include "gis.h"
#include "dbmi.h"
#include <shapefil.h>
#include "local_structs.h"
#include "local_proto.h"

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

struct TableField {
    int index;
    int type;
};

static int add_table_fields(DBFHandle dbf, dbTable *table,
                            std::vector<TableField> &fields)
{
    const int columns = db_get_table_number_of_columns(table);
    for (int col = 0; col < columns; ++col) {
        dbColumn *column = db_get_table_column(table, col);
        const char *name = db_get_column_name(column);
        const int sqltype = db_get_column_sqltype(column);
        const int type = db_sqltype_to_Ctype(sqltype);
        int index;
        switch (type) {
        case DB_C_TYPE_INT:
            index = DBFAddField(dbf, name, FTInteger, 11, 0);
            break;
        case DB_C_TYPE_DOUBLE:
            index = DBFAddField(dbf, name, FTDouble, 16, 6);
            break;
        case DB_C_TYPE_STRING:
            index = DBFAddField(dbf, name, FTString,
                                std::clamp(db_get_column_length(column), 1, 254),
                                0);
            break;
        default:
            fprintf(stderr, "Unsupported type %s of column %s\n",
                    db_sqltype_name(sqltype), name);
            index = -1;
            fields.push_back({index, type});
            continue;
        }
        if (index < 0) {
            fprintf(stderr, "Unable to create DBF field %s\n", name);
            return -1;
        }
        fields.push_back({index, type});
    }
    return 0;
}

static int write_table_record(DBFHandle dbf, dbCursor &cursor, dbTable *table,
                              int row, const std::vector<TableField> &fields)
{
    int more;
    if (db_fetch(&cursor, DB_NEXT, &more) != DB_OK)
        return -1;

    for (size_t col = 0; col < fields.size(); ++col) {
        const TableField &field = fields[col];
        if (field.index < 0)
            continue;

        dbColumn *column = db_get_table_column(table, static_cast<int>(col));
        dbValue *value = db_get_column_value(column);
        int written;
        if (!more || db_test_value_isnull(value)) {
            written = DBFWriteNULLAttribute(dbf, row, field.index);
        }
        else {
            switch (field.type) {
            case DB_C_TYPE_INT:
                written = DBFWriteIntegerAttribute(dbf, row, field.index,
                                                   db_get_value_int(value));
                break;
            case DB_C_TYPE_DOUBLE:
                written = DBFWriteDoubleAttribute(dbf, row, field.index,
                                                  db_get_value_double(value));
                break;
            case DB_C_TYPE_STRING:
                written = DBFWriteStringAttribute(dbf, row, field.index,
                                                  db_get_value_string(value));
                break;
            default:
                /* Unsupported types */
                continue;
            }
        }

        if (!written) {
            fprintf(stderr, "Unable to write DBF field %s\n",
                    db_get_column_name(column));
            return -1;
        }
    }

    return 0;
}

int load_dbf_from_table(DBFHandle dbf, fieldDescriptor *hFD, char *table_name,
                        char *key)
{
    /* Transfer data from table to a dbf file on disk */
    std::unique_ptr<dbDriver, decltype(&db_shutdown_driver)>
        driver(db_start_driver(nullptr), db_shutdown_driver);
    if (!driver) {
        fprintf(stderr, "Unable to open DBMI driver.\n");
        return -1;
    }

    dbHandle handle;
    db_init_handle(&handle);
    int status = db_set_handle(&handle, nullptr, nullptr);
    if (status == DB_OK)
        status = db_open_database(driver.get(), &handle);
    db_free_handle(&handle);
    if (status != DB_OK) {
        fprintf(stderr, "Unable to open database.\n");
        return -1;
    }

    /* Local */
    std::vector<TableField> fields;
    dbString stmt;
    db_init_string(&stmt);

    /* Get the number of records */
    const int nrec = hFD[0].nRec;

    /* Loop */
    /* Loop through all the records and write out the fields */
    int result = 0;
    for (int row = 0; row < nrec && result == 0; ++row) {
        const int cat = hFD[1].fldRecs[row].intField;
        const std::string query = std::string("select * from ") + table_name +
            " where " + key + " = " + std::to_string(cat);
        dbCursor cursor;
        if (db_set_string(&stmt, query.c_str()) != DB_OK ||
            db_open_select_cursor(driver.get(), &stmt, &cursor,
                                  DB_SEQUENTIAL) != DB_OK) {
            fprintf(stderr, "Unable to open cursor.\n");
            result = -1;
            break;
        }

        dbTable *table = db_get_cursor_table(&cursor);
        if (row == 0)
            result = add_table_fields(dbf, table, fields);
        if (result == 0)
            result = write_table_record(dbf, cursor, table, row, fields);
        if (db_close_cursor(&cursor) != DB_OK)
            result = -1;
    }

    db_free_string(&stmt);
    if (db_close_database(driver.get()) != DB_OK)
        result = -1;
    return result;
}
