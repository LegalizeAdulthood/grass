include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-arc-poly main.cpp)
target_process_features(grass-v-in-arc-poly)
target_link_libraries(grass-v-in-arc-poly PRIVATE grass-gis)
add_dependencies(grass-v-in-arc-poly
    grass-arc-poly-extract grass-arc-poly-permute grass-v-in-arc grass-v-support)
if(CMAKE_CONFIGURATION_TYPES)
    target_compile_definitions(grass-v-in-arc-poly PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd/$<CONFIG>")
else()
    target_compile_definitions(grass-v-in-arc-poly PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd")
endif()
set_target_properties(grass-v-in-arc-poly PROPERTIES
    OUTPUT_NAME v.in.arc.poly
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-arc-poly "Vector")
