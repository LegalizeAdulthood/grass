include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-weight2 input.cpp main.cpp main_loop.cpp parse.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-weight2 PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_include_directories(grass-r-weight2 PRIVATE "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/raster/r.reclass/cmd")
target_process_features(grass-r-weight2)
target_link_libraries(grass-r-weight2 PRIVATE grass-r-reclass-rules)
add_dependencies(grass-r-weight2 grass-r-mapcalc grass-g-remove)
set_target_properties(grass-r-weight2 PROPERTIES
    OUTPUT_NAME r.weight2
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-weight2 "Raster")
