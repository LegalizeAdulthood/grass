add_executable(grass-r-sunmask main.cpp g_solposition.cpp solpos00.cpp)
target_include_directories(grass-r-sunmask PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-sunmask PRIVATE grass-gis grass-proj)
set_target_properties(grass-r-sunmask PROPERTIES
    OUTPUT_NAME r.sunmask
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-sunmask "Raster")
