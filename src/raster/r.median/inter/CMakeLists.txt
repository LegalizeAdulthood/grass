include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-median-inter main.cpp)
set(zonal_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND zonal_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-median-inter PRIVATE
    GRASS_ZONAL_DIRECTORY="${zonal_directory}")
target_process_features(grass-r-median-inter)
target_link_libraries(grass-r-median-inter PRIVATE grass-gis)
add_dependencies(grass-r-median-inter grass-r-median)
set_target_properties(grass-r-median-inter PROPERTIES
    OUTPUT_NAME r.median
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-median-inter "Raster/Interactive")
