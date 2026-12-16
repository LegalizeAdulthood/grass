include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-transects main.cpp trig.cpp vect.cpp decl.cpp)
target_process_features(grass-v-in-transects)
target_link_libraries(grass-v-in-transects PRIVATE grass-vect32 grass-dig-atts grass-gis)
add_dependencies(grass-v-in-transects grass-v-build)
set_target_properties(grass-v-in-transects PROPERTIES
    OUTPUT_NAME v.in.transects
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-transects "Vector")
