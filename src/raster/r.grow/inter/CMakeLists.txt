include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-grow-inter main.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-grow-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-grow-inter)
target_link_libraries(grass-r-grow-inter PRIVATE grass-gis)
add_dependencies(grass-r-grow-inter grass-r-grow)
set_target_properties(grass-r-grow-inter PROPERTIES
    OUTPUT_NAME r.grow
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-grow-inter "Raster/Interactive")
