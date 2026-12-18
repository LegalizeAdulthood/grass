add_executable(grass-v-out-shape
    database.cpp dbmi.cpp extract.cpp main.cpp private.cpp)
target_link_libraries(grass-v-out-shape PRIVATE
    grass-vect32 grass-dig-atts grass-gis grass-dbmi shapelib::shp)
set_target_properties(grass-v-out-shape PROPERTIES
    OUTPUT_NAME v.out.shape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-shape "Vector")

grass_install_commands(vector-shape grass-v-out-shape)
