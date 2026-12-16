include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-buffer-inter main.cpp getdists.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-buffer-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-buffer-inter)
target_link_libraries(grass-r-buffer-inter PRIVATE grass-gis grass-vask)
add_dependencies(grass-r-buffer-inter grass-r-buffer)
set_target_properties(grass-r-buffer-inter PROPERTIES
    OUTPUT_NAME r.buffer
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-buffer-inter "Raster/Interactive")
