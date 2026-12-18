include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-v-support support.cpp)
target_process_features(grass-v-support)
target_link_libraries(grass-v-support PRIVATE grass-gis)
add_dependencies(grass-v-support grass-v-build grass-modcats)
set_target_properties(grass-v-support PROPERTIES
    OUTPUT_NAME v.support
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-support "Vector")

install(TARGETS grass-v-support RUNTIME DESTINATION cmd COMPONENT vector-core)
