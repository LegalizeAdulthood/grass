function(add_dbmi_command program)
    add_executable(grass-db-${program} ${ARGN})
    target_link_libraries(grass-db-${program} PRIVATE grass-dbmi grass-gis)
    set_target_properties(grass-db-${program}
        PROPERTIES OUTPUT_NAME "db.${program}")
    target_folder(grass-db-${program} "Database")
endfunction()

add_dbmi_command(connect connect.cpp)
add_dbmi_command(drivers drivers.cpp)
