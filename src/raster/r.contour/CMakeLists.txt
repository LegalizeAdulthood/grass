include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-contour main.cpp cont.cpp line_cent.cpp)
target_process_features(grass-r-contour)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-contour PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
add_dependencies(grass-r-contour grass-v-support)
target_link_libraries(grass-r-contour PRIVATE grass-gis grass-vect32 grass-dig-atts)
set_target_properties(grass-r-contour PROPERTIES
    OUTPUT_NAME r.contour
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-contour "Raster")
