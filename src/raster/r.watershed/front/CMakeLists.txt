include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-watershed main.cpp)
set(engine_directory etc/water)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND engine_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-watershed PRIVATE
    GRASS_WATERSHED_ENGINE_DIRECTORY="${engine_directory}")
target_process_features(grass-r-watershed)
target_link_libraries(grass-r-watershed PRIVATE grass-gis)
add_dependencies(grass-r-watershed grass-r-watershed-ram grass-r-watershed-seg)
set_target_properties(grass-r-watershed PROPERTIES
    OUTPUT_NAME r.watershed
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-watershed "Raster")
