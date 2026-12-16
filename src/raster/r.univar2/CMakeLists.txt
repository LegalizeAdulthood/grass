add_executable(grass-r-univar main.cpp)
target_link_libraries(grass-r-univar PRIVATE grass-gis)
set_target_properties(grass-r-univar PROPERTIES
    OUTPUT_NAME r.univar
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-univar "Raster")
