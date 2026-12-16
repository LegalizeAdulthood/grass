add_library(grass-r-watershed-storage STATIC
    bseg_close.cpp
    bseg_get.cpp
    bseg_open.cpp
    bseg_put.cpp
    bseg_read.cpp
    bseg_write.cpp
    cseg_close.cpp
    cseg_get.cpp
    cseg_open.cpp
    cseg_put.cpp
    cseg_read.cpp
    cseg_write.cpp
    dseg_close.cpp
    dseg_get.cpp
    dseg_open.cpp
    dseg_put.cpp
    dseg_read.cpp
    dseg_write.cpp
    sseg_close.cpp
    sseg_get.cpp
    sseg_open.cpp
    sseg_put.cpp
)
target_include_directories(grass-r-watershed-storage PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-watershed-storage PUBLIC grass-gis grass-segment)
target_folder(grass-r-watershed-storage "Raster")
