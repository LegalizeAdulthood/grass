include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-mode-inter main.cpp)
set(zonal_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND zonal_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-mode-inter PRIVATE
    GRASS_ZONAL_DIRECTORY="${zonal_directory}")
target_process_features(grass-r-mode-inter)
target_link_libraries(grass-r-mode-inter PRIVATE grass-gis)
add_dependencies(grass-r-mode-inter grass-r-mode)
set_target_properties(grass-r-mode-inter PROPERTIES
    OUTPUT_NAME r.mode
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-mode-inter "Raster/Interactive")
