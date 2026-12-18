add_executable(grass-r-in-utm main.cpp isnumber.cpp row_col.cpp utm_value.cpp value.cpp)
target_link_libraries(grass-r-in-utm PRIVATE grass-geocentric-options grass-coorcnv grass-rowio grass-gis)
target_include_directories(grass-r-in-utm PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-r-in-utm PROPERTIES
    OUTPUT_NAME r.in.utm
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-utm "Contributed")

grass_install_commands(contributed-utilities grass-r-in-utm)
