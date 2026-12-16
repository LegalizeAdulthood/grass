add_executable(grass-v-reclass-inter reclass.cpp maketable.cpp dots.cpp)
target_include_directories(grass-v-reclass-inter PRIVATE "../cmd")
target_link_libraries(grass-v-reclass-inter PRIVATE
    grass-vector-reclass-geometry grass-edit grass-vask grass-gis)
set_target_properties(grass-v-reclass-inter PROPERTIES
    OUTPUT_NAME v.reclass
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-reclass-inter "Vector")
