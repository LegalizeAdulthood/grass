add_executable(grass-r-sun main.cpp)
target_include_directories(grass-r-sun PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-sun PRIVATE grass-gis grass-proj grass-linkm)
set_target_properties(grass-r-sun PROPERTIES
    OUTPUT_NAME r.sun
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-sun "Raster")
