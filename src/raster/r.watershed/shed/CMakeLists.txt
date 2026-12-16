include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-watershed-inter
    accum_down.cpp
    basin_maps.cpp
    com_line.cpp
    file_in.cpp
    free.cpp
    insert_cat.cpp
    intro.cpp
    main.cpp
    print.cpp
    read.cpp
    valid.cpp
)
set(engine_directory etc/water)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND engine_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-watershed-inter PRIVATE
    GRASS_WATERSHED_ENGINE_DIRECTORY="${engine_directory}")
target_process_features(grass-r-watershed-inter)
target_link_libraries(grass-r-watershed-inter PRIVATE grass-gis grass-linkm)
add_dependencies(grass-r-watershed-inter
    grass-r-watershed-ram grass-r-watershed-seg)
set_target_properties(grass-r-watershed-inter PROPERTIES
    OUTPUT_NAME r.watershed
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-watershed-inter "Raster/Interactive")
