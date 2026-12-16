include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-rescale-inter main.cpp ask.cpp ../cmd/get_range.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-rescale-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-rescale-inter)
target_link_libraries(grass-r-rescale-inter PRIVATE grass-gis grass-vask)
add_dependencies(grass-r-rescale-inter grass-r-rescale)
set_target_properties(grass-r-rescale-inter PROPERTIES
    OUTPUT_NAME r.rescale
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-rescale-inter "Raster/Interactive")
