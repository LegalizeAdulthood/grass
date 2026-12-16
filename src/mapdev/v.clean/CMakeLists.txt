add_executable(grass-v-clean Vclean.cpp)
target_link_libraries(grass-v-clean PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-clean PROPERTIES
    OUTPUT_NAME v.clean
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-clean "Vector")
