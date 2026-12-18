include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
configure_file("${PROJECT_SOURCE_DIR}/src/libes/dbmi/clients/db.attr" "${PROJECT_BINARY_DIR}/etc/db.attr" COPYONLY)
add_executable(grass-d-what-db main.cpp show.cpp attr.cpp)
target_link_libraries(grass-d-what-db PRIVATE grass-display grass-raster grass-dbmi grass-datetime grass-gis)
target_include_directories(grass-d-what-db PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-what-db PROPERTIES
    OUTPUT_NAME d.what.db
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-what-db "Display")
target_process_features(grass-d-what-db)

grass_install_commands(display-query grass-d-what-db)
