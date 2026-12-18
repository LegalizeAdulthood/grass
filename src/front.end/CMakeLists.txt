include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-front-end main.cpp)
target_link_libraries(grass-front-end PRIVATE grass-gis)
target_include_directories(grass-front-end PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
target_process_features(grass-front-end)
target_compile_definitions(grass-front-end PRIVATE
    GRASS_FRONT_COMMAND_DIRECTORY="cmd$<$<BOOL:${CMAKE_CONFIGURATION_TYPES}>:/$<CONFIG>>")
set_target_properties(grass-front-end PROPERTIES
    OUTPUT_NAME front.end
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-front-end "General")

grass_install_runtime(bin session-layout grass-front-end)
