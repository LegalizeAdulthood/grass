add_library(grass-spline-raster-scratch STATIC raster_scratch.cpp)
target_link_libraries(grass-spline-raster-scratch PRIVATE grass-gis)
target_folder(grass-spline-raster-scratch "Vector")

add_executable(grass-v-surf-rst main.cpp)
target_link_libraries(grass-v-surf-rst PRIVATE
    grass-spline-raster-scratch grass-rst-interp-float grass-rst-data
    grass-rst-tree grass-vect32 grass-gis)
set_target_properties(grass-v-surf-rst PROPERTIES
    OUTPUT_NAME v.surf.rst
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-surf-rst "Vector")
