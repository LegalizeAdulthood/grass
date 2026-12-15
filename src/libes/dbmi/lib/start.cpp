#include <dbmi/driver_process.h>

#include <cstring>
#include <memory>
#include <new>
#include <string>

/* Read the installed driver catalog, then connect a child process to
 * two pipes carrying the client requests and driver replies.
 */
dbDriver *db_start_driver(const char *name)
{
    /* An empty name selects the driver in the current connection. */
    if (!name || !*name)
    {
        dbConnection connection = {};
        db_get_connection(&connection);
        name = connection.driverName;
    }
    if (!name || !*name)
    {
        db_error("no database driver configured");
        return nullptr;
    }

    std::unique_ptr<dbDbmscap, decltype(&db_free_dbmscap)> catalog(
        db_read_dbmscap(), db_free_dbmscap);
    dbDbmscap *entry = catalog.get();
    while (entry && std::strcmp(entry->driverName, name) != 0)
        entry = entry->next;
    if (!entry)
    {
        if (db_get_error_code() == DB_OK)
        {
            const std::string message = std::string("no such database driver: ") + name;
            db_error(message.c_str());
        }
        return nullptr;
    }

    std::unique_ptr<DbmiProcess> process(new (std::nothrow) DbmiProcess);
    if (!process)
    {
        db_memory_error();
        return nullptr;
    }

    dbDriver &driver = process->driver;
    db_copy_dbmscap_entry(&driver.dbmscap, entry);
    if (!start_dbmi_process(*process))
        return nullptr;

    /* Use unbuffered I/O unless the driver build requests buffering. */
#ifndef USE_BUFFERED_IO
    setbuf(driver.send, nullptr);
    setbuf(driver.recv, nullptr);
#endif
    db_set_protocol_fds(driver.send, driver.recv);
    int status;
    if (db_recv_return_code(&status) != DB_OK || status != DB_OK)
    {
        db_shutdown_driver(&process.release()->driver);
        return nullptr;
    }

    return &process.release()->driver;
}
