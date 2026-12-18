include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-r-in-elas-inter main.cpp)
target_link_libraries(grass-r-in-elas-inter PRIVATE grass-gis)
target_include_directories(grass-r-in-elas-inter PRIVATE "${PROJECT_SOURCE_DIR}/src.contrib/NPS"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_process_features(grass-r-in-elas-inter)
set(elas_command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND elas_command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-in-elas-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${elas_command_directory}")
add_dependencies(grass-r-in-elas-inter grass-r-in-elas)
set_target_properties(grass-r-in-elas-inter PROPERTIES
    OUTPUT_NAME r.in.elas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-in-elas-inter "Raster")
grass_install_interactive(raster-elas grass-r-in-elas-inter)
grass_install_frontends(raster-elas r.in.elas)
