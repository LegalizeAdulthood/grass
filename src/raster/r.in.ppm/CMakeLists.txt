include(CheckCXXSymbolExists)
check_cxx_symbol_exists(_spawnvp process.h HAVE_SPAWNVP)

add_executable(grass-r-in-ppm r.in.ppm.cpp)
target_compile_definitions(grass-r-in-ppm PRIVATE
    $<$<BOOL:${HAVE_SPAWNVP}>:HAVE_SPAWNVP>)
target_include_directories(grass-r-in-ppm PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-in-ppm PRIVATE grass-gis)
set_target_properties(grass-r-in-ppm PROPERTIES
    OUTPUT_NAME r.in.ppm
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-ppm "Raster")
