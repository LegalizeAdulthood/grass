add_library(grass-display-vector-style STATIC avl.c)
set_target_properties(grass-display-vector-style PROPERTIES C_STANDARD 90 C_STANDARD_REQUIRED ON)
target_include_directories(grass-display-vector-style PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-display-vector-style "Display")

add_executable(grass-d-vect-line d.vect.line.cpp)
target_link_libraries(grass-d-vect-line PRIVATE grass-display-vector-style grass-display grass-raster grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-d-vect-line PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-vect-line PROPERTIES
    OUTPUT_NAME d.vect.line
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-vect-line "Display")

grass_install_commands(display-geometry grass-d-vect-line)
