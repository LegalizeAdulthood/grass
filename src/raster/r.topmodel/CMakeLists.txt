include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-topmodel
    check_ready.cpp
    file_io.cpp
    infiltration.cpp
    main.cpp
    misc.cpp
    topmodel.cpp
)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-topmodel PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_process_features(grass-r-topmodel)
target_link_libraries(grass-r-topmodel PRIVATE grass-gis grass-linkm)
add_dependencies(grass-r-topmodel
    grass-g-region grass-r-fill-dir grass-r-mapcalc grass-r-topidx)
if(TARGET grass-r-avgstats)
    target_compile_definitions(grass-r-topmodel PRIVATE
        GRASS_PERL_EXECUTABLE="${PERL_EXECUTABLE}")
    add_dependencies(grass-r-topmodel grass-r-avgstats)
endif()
set_target_properties(grass-r-topmodel PROPERTIES
    OUTPUT_NAME r.topmodel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-topmodel "Raster")
