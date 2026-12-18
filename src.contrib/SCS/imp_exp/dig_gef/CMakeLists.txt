add_executable(grass-v-out-gef
    v.exp_gef.cpp
    head_info.cpp
    write_ghead.cpp
    write_glines.cpp
    write_gpnts.cpp
    write_gfeatr.cpp)
target_link_libraries(grass-v-out-gef PRIVATE
    grass-scs-export-projection grass-vect32 grass-gis grass-vask)
set_target_properties(grass-v-out-gef PROPERTIES
    OUTPUT_NAME v.out.gef
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-gef "Vector")

grass_install_commands(vector-interchange grass-v-out-gef)
