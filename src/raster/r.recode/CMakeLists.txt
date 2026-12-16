add_executable(grass-r-recode main.cpp read_rules.cpp recode.cpp)
target_include_directories(grass-r-recode PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-recode PRIVATE grass-gis)
set_target_properties(grass-r-recode PROPERTIES
    OUTPUT_NAME r.recode
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-recode "Raster")
