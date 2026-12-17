find_package(GDAL CONFIG REQUIRED)

add_executable(grass-r-in-gdal main.cpp)
target_include_directories(grass-r-in-gdal PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-in-gdal PRIVATE GDAL::GDAL grass-gis grass-imagery grass-proj)
set_target_properties(grass-r-in-gdal PROPERTIES
    OUTPUT_NAME r.in.gdal
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-gdal "Raster")

install(TARGETS grass-r-in-gdal RUNTIME DESTINATION cmd COMPONENT raster-gdal)
