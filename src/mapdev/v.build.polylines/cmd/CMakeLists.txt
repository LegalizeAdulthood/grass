add_library(grass-vector-polyline-walk STATIC line_coords.cpp walk.cpp)
target_link_libraries(grass-vector-polyline-walk PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-polyline-walk "Vector")

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-build-polylines main.cpp)
target_process_features(grass-v-build-polylines)
target_include_directories(grass-v-build-polylines PRIVATE "${PROJECT_SOURCE_DIR}/src/mapdev/private")
target_link_libraries(grass-v-build-polylines PRIVATE grass-vector-polyline-walk grass-vect32 grass-gis)
add_dependencies(grass-v-build-polylines grass-v-support)
if(CMAKE_CONFIGURATION_TYPES)
    target_compile_definitions(grass-v-build-polylines PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd/$<CONFIG>")
else()
    target_compile_definitions(grass-v-build-polylines PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd")
endif()
set_target_properties(grass-v-build-polylines PROPERTIES
    OUTPUT_NAME v.build.polylines
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-build-polylines "Vector")
