#include "measurement_database.h"

#include <charconv>
#include <cmath>
#include <cstdio>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>

#include "dbmi.h"

namespace
{
void require_dbmi(int result, const char *message)
{
    if (result == DB_OK)
        return;
    const char *detail = db_get_error_msg();
    throw std::runtime_error(detail && *detail ? std::string(message) + ": " + detail :
                                                std::string(message));
}

class Database
{
public:
    Database() : driver_(db_start_driver(nullptr), db_shutdown_driver)
    {
        if (!driver_)
            require_dbmi(DB_FAILED, "Unable to start the configured database driver");

        dbConnection connection{};
        db_get_connection(&connection);
        dbHandle handle{};
        db_init_handle(&handle);
        const std::unique_ptr<dbHandle, decltype(&db_free_handle)> cleanup(&handle, db_free_handle);
        require_dbmi(db_set_handle(&handle, connection.databaseName, nullptr),
                     "Unable to set the database handle");
        require_dbmi(db_open_database(driver_.get(), &handle),
                     "Unable to open the configured database");
        open_ = true;
    }

    ~Database()
    {
        if (open_)
            db_close_database(driver_.get());
    }

    dbDriver *driver() const { return driver_.get(); }

    void close()
    {
        open_ = false;
        require_dbmi(db_close_database(driver_.get()), "Unable to close the database");
    }

private:
    std::unique_ptr<dbDriver, decltype(&db_shutdown_driver)> driver_;
    bool open_ = false;
};

CELL category_key(dbColumn *column, dbValue *value)
{
    const int type = db_sqltype_to_Ctype(db_get_column_sqltype(column));
    if (type == DB_C_TYPE_INT)
        return db_get_value_int(value);
    if (type == DB_C_TYPE_DOUBLE)
    {
        const double number = db_get_value_double(value);
        if (std::trunc(number) == number && number >= std::numeric_limits<CELL>::min() &&
            number <= std::numeric_limits<CELL>::max())
            return static_cast<CELL>(number);
    }
    if (type == DB_C_TYPE_STRING)
    {
        const std::string_view text = db_get_value_string(value);
        const std::size_t first = text.find_first_not_of(" \t");
        if (first != std::string_view::npos)
        {
            const char *end = text.data() + text.find_last_not_of(" \t") + 1;
            const char *start = text.data() + first;
            if (*start == '+')
                ++start;
            CELL category = 0;
            const std::from_chars_result parsed = std::from_chars(start, end, category);
            if (parsed.ec == std::errc() && parsed.ptr == end)
                return category;
        }
    }
    throw std::runtime_error("A database category key is outside the integer range");
}

std::unordered_set<CELL> existing_keys(dbDriver *driver, const MeasurementSql &sql,
                                       MeasurementUpdate &stats)
{
    dbString statement{};
    db_init_string(&statement);
    const std::unique_ptr<dbString, decltype(&db_free_string)> text(&statement, db_free_string);
    require_dbmi(db_set_string(&statement, sql.select_keys().c_str()),
                 "Unable to prepare the category key query");

    dbCursor cursor{};
    require_dbmi(db_open_select_cursor(driver, &statement, &cursor, DB_SEQUENTIAL),
                 "Unable to read existing category keys");
    std::unique_ptr<dbCursor, decltype(&db_close_cursor)> cleanup(&cursor, db_close_cursor);
    dbColumn *column = db_get_table_column(db_get_cursor_table(&cursor), 0);
    if (!column)
        throw std::runtime_error("The database did not return a key column");

    std::unordered_set<CELL> keys;
    int more = 0;
    do
    {
        require_dbmi(db_fetch(&cursor, DB_NEXT, &more), "Unable to read a database category key");
        if (more)
        {
            ++stats.selected;
            dbValue *value = db_get_column_value(column);
            if (!db_test_value_isnull(value))
                keys.insert(category_key(column, value));
        }
    }
    while (more);

    require_dbmi(db_close_cursor(cleanup.release()), "Unable to close the category key query");
    return keys;
}

struct PlannedUpdate
{
    CELL category;
    std::string statement;
};
}

MeasurementUpdate update_database_measurements(const MeasurementSql &sql,
                                                const std::vector<VectorMeasurement> &rows)
{
    Database database;
    MeasurementUpdate stats;
    const std::unordered_set<CELL> keys = existing_keys(database.driver(), sql, stats);

    // Prepare every eligible statement before writing any rows. Add missing
    // categories for inserts and update existing categories for other modes.
    std::vector<PlannedUpdate> updates;
    for (const VectorMeasurement &row : rows)
    {
        std::optional<std::string> statement = sql.write(row);
        if (!statement)
        {
            ++stats.duplicate_coordinates;
            G_warning("Category %d has more than one point. Coordinates were left unchanged.",
                      row.category);
            continue;
        }

        const bool exists = keys.count(row.category) != 0;
        if (exists)
            ++stats.existing;
        else
            ++stats.missing;
        if (exists != sql.inserts_categories())
            updates.push_back({row.category, std::move(*statement)});
    }

    dbString statement{};
    db_init_string(&statement);
    const std::unique_ptr<dbString, decltype(&db_free_string)> cleanup(&statement, db_free_string);
    constexpr std::size_t max_errors = 10;
    for (const PlannedUpdate &entry : updates)
    {
        require_dbmi(db_set_string(&statement, entry.statement.c_str()),
                     "Unable to prepare a vector measurement update");
        if (db_execute_immediate(database.driver(), &statement) == DB_OK)
            ++stats.updated;
        else
        {
            ++stats.errors;
            std::fprintf(stderr, "Unable to write database category %d\n", entry.category);
            if (stats.errors >= max_errors)
                break;
        }
    }
    database.close();
    return stats;
}
