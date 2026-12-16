include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-gshhs main.cpp)
target_process_features(grass-v-in-gshhs)
target_include_directories(grass-v-in-gshhs PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-v-in-gshhs PRIVATE
    grass-proj grass-vect32 grass-dig-atts grass-gis)
add_dependencies(grass-v-in-gshhs grass-v-build)
set_target_properties(grass-v-in-gshhs PROPERTIES
    OUTPUT_NAME v.in.gshhs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-gshhs "Vector")
