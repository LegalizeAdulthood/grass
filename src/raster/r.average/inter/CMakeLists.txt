include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-average-inter main.cpp)
set(zonal_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND zonal_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-average-inter PRIVATE
    GRASS_ZONAL_DIRECTORY="${zonal_directory}")
target_process_features(grass-r-average-inter)
target_link_libraries(grass-r-average-inter PRIVATE grass-gis)
add_dependencies(grass-r-average-inter grass-r-average)
set_target_properties(grass-r-average-inter PROPERTIES
    OUTPUT_NAME r.average
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-average-inter "Raster/Interactive")
