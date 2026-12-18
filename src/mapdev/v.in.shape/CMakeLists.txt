add_executable(grass-v-in-shape
    basename.cpp category.cpp import.cpp lines.cpp main.cpp polygon.cpp
    vmap_import.cpp)
target_link_libraries(grass-v-in-shape PRIVATE
    grass-btree grass-vect32 grass-dig-atts grass-gis shapelib::shp)
set_target_properties(grass-v-in-shape PROPERTIES
    OUTPUT_NAME v.in.shape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-shape "Vector")

grass_install_commands(vector-shape grass-v-in-shape)
