add_executable(grass-d-db main.cpp point.cpp)
target_link_libraries(grass-d-db PRIVATE grass-display grass-raster grass-dbmi grass-datetime grass-dlg grass-gis)
target_include_directories(grass-d-db PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-db PROPERTIES
    OUTPUT_NAME d.db
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-db "Display")
