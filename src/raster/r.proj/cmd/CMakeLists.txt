add_executable(grass-r-proj main.cpp bordwalk.cpp readcell.cpp nearest.cpp bilinear.cpp cubic.cpp)
target_include_directories(grass-r-proj PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-proj PRIVATE grass-gis grass-proj)
set_target_properties(grass-r-proj PROPERTIES
    OUTPUT_NAME r.proj
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-proj "Raster")
