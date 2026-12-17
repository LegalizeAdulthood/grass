add_library(grass-vector-site-samples STATIC vector_site_samples.cpp)
target_link_libraries(grass-vector-site-samples PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-site-samples "Vector")

add_executable(grass-v-to-sites main.cpp)
target_link_libraries(grass-v-to-sites PRIVATE
    grass-vector-site-samples grass-site-file grass-vect32 grass-gis)
set_target_properties(grass-v-to-sites PROPERTIES
    OUTPUT_NAME v.to.sites
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-to-sites "Vector")
