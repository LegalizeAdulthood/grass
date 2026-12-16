add_executable(grass-v-in-atlas
    atl2dig1.cpp atl2dig2.cpp grfix.cpp isle.cpp record.cpp vinatnrcs.cpp)
target_link_libraries(grass-v-in-atlas PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-in-atlas PROPERTIES
    OUTPUT_NAME v.in.atlas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-atlas "Vector")
