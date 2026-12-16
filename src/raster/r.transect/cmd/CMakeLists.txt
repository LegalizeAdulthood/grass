include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-transect main.cpp parse_line.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-transect PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-transect)
target_link_libraries(grass-r-transect PRIVATE grass-gis)
add_dependencies(grass-r-transect grass-r-profile)
set_target_properties(grass-r-transect PROPERTIES
    OUTPUT_NAME r.transect
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-transect "Raster")
