find_package(GDAL CONFIG REQUIRED)

add_executable(grass-r-out-gdal main.cpp)
target_include_directories(grass-r-out-gdal PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-out-gdal PRIVATE GDAL::GDAL grass-gis grass-proj)
set_target_properties(grass-r-out-gdal PROPERTIES
    OUTPUT_NAME r.out.gdal
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-gdal "Raster")

grass_install_commands(raster-gdal grass-r-out-gdal)
