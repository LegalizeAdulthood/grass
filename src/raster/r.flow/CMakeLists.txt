add_executable(grass-r-flow calc.13.cpp io.13.cpp mem.13.cpp aspect.13.cpp precomp.13.cpp)
target_include_directories(grass-r-flow PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-flow PRIVATE grass-gis grass-vect32 grass-bitmap grass-linkm grass-segment)
set_target_properties(grass-r-flow PROPERTIES
    OUTPUT_NAME r.flow
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-flow "Raster")
