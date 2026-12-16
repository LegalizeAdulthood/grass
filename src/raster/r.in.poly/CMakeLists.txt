add_library(grass-poly-raster STATIC
    get_item.cpp
    getformat.cpp
    poly2rast.cpp
    raster.cpp)
target_link_libraries(grass-poly-raster PRIVATE grass-gis)
target_folder(grass-poly-raster "Raster")

add_executable(grass-r-in-poly main.cpp)
target_link_libraries(grass-r-in-poly PRIVATE grass-poly-raster grass-gis)
set_target_properties(grass-r-in-poly PROPERTIES
    OUTPUT_NAME r.in.poly
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-poly "Raster")
