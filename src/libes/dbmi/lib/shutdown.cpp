#include <dbmi/driver_process.h>

#include <type_traits>

/* Shutdown closes the communication streams and frees the driver record
 * allocated by db_start_driver. Callers release it through this function.
 */
int db_shutdown_driver(dbDriver *driver)
{
    if (!driver)
        return -1;

    static_assert(std::is_standard_layout<DbmiProcess>::value,
                  "the driver is the first member of its process record");
    DbmiProcess *process = reinterpret_cast<DbmiProcess *>(driver);

    /* Closing the request stream signals EOF to the child. */
    db_set_protocol_fds(nullptr, nullptr);
    fclose(driver->send);
    fclose(driver->recv);

    /* Reap this driver without consuming another child's exit status. */
    const int status = wait_dbmi_process(*process);
    delete process;
    return status;
}
