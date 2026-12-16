add_executable(grass-r-drain main.cpp filldir.cpp resolve.cpp tinf.cpp)
target_include_directories(grass-r-drain PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-drain PRIVATE grass-gis grass-segment)
set_target_properties(grass-r-drain PROPERTIES
    OUTPUT_NAME r.drain
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-drain "Raster")
