include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-tig-basic v.in.tig.bas.cpp)
target_process_features(grass-v-in-tig-basic)
target_link_libraries(grass-v-in-tig-basic PRIVATE
    grass-coorcnv grass-vect32 grass-dig-atts grass-gis)
add_dependencies(grass-v-in-tig-basic grass-v-build)
set_target_properties(grass-v-in-tig-basic PROPERTIES
    OUTPUT_NAME v.in.tig.basic
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-tig-basic "Vector")
