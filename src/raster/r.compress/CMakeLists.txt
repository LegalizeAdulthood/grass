add_library(grass-r-compress-common STATIC compress.cpp)
target_include_directories(grass-r-compress-common PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-compress-common PUBLIC grass-gis)
target_folder(grass-r-compress-common "Raster")

add_subdirectory(cmd)
add_subdirectory(inter)
