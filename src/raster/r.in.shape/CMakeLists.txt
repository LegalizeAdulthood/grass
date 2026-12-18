find_package(shapelib CONFIG REQUIRED)

add_executable(grass-r-in-shape main.cpp)
target_link_libraries(grass-r-in-shape PRIVATE
    grass-poly-raster grass-vect32 grass-gis shapelib::shp)
set_target_properties(grass-r-in-shape PROPERTIES
    OUTPUT_NAME r.in.shape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-shape "Raster")

grass_install_command_provider(shapelib::shp raster-tools grass-r-in-shape)
