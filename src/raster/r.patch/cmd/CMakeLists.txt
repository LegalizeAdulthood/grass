add_executable(grass-r-patch main.cpp do_patch.cpp support.cpp)
target_link_libraries(grass-r-patch PRIVATE grass-gis)
set_target_properties(grass-r-patch PROPERTIES
    OUTPUT_NAME r.patch
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-patch "Raster")
