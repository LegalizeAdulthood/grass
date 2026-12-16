add_executable(grass-v-rm-dangles main.cpp)
target_link_libraries(grass-v-rm-dangles PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-rm-dangles PROPERTIES
    OUTPUT_NAME v.rm.dangles
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-rm-dangles "Vector")
