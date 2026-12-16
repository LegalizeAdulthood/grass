add_executable(grass-v-out-mif main.cpp plot.cpp)
target_link_libraries(grass-v-out-mif PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-out-mif PROPERTIES
    OUTPUT_NAME v.out.mif
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-mif "Vector")
