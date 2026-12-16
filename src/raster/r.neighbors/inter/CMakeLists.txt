include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-neighbors-inter
    main.cpp
    ask_method.cpp
    ask_nsize.cpp
    ask_title.cpp
    explain.cpp
    new_screen.cpp
    scan_int.cpp)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-neighbors-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-neighbors-inter)
target_link_libraries(grass-r-neighbors-inter PRIVATE grass-gis)
add_dependencies(grass-r-neighbors-inter grass-r-neighbors)
set_target_properties(grass-r-neighbors-inter PROPERTIES
    OUTPUT_NAME r.neighbors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-neighbors-inter "Raster/Interactive")
