add_executable(grass-v-out-idrisi main.cpp)
target_link_libraries(grass-v-out-idrisi PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-out-idrisi PROPERTIES
    OUTPUT_NAME v.out.idrisi
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-idrisi "Vector")
