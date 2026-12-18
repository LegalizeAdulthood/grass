# The unixODBC package supplies the dependencies needed for static linkage.
find_package(unofficial-unixodbc CONFIG QUIET)
if(TARGET unofficial::unixodbc::unixodbc)
    set(odbc_target unofficial::unixodbc::unixodbc)
else()
    find_package(ODBC REQUIRED)
    set(odbc_target ODBC::ODBC)
endif()

include(CheckIncludeFileCXX)
check_include_file_cxx(windows.h HAVE_WINDOWS_H)

add_executable(grass-dbmi-odbc
    connect.cpp
    cursor.cpp
    db.cpp
    describe.cpp
    driver.cpp
    error.cpp
    execute.cpp
    fetch.cpp
    listdb.cpp
    listtab.cpp
    main.cpp
    select.cpp
    table.cpp)
target_link_libraries(grass-dbmi-odbc PRIVATE
    grass-dbmi-driver
    grass-dbmi-stubs
    ${odbc_target})
target_include_directories(grass-dbmi-odbc PRIVATE ..)
if(HAVE_WINDOWS_H)
    target_compile_definitions(grass-dbmi-odbc PRIVATE HAVE_WINDOWS_H)
endif()
set_target_properties(grass-dbmi-odbc PROPERTIES
    OUTPUT_NAME odbc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver/db$<0:>")
target_folder(grass-dbmi-odbc "Libraries/DBMI/Drivers")

grass_install_runtime(driver/db dbmi-odbc grass-dbmi-odbc)
