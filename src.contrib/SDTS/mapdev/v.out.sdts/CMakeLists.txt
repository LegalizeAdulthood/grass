add_library(grass-sdts-out-metadata STATIC
    spatial_ref.cpp errors.cpp utm_ll.cpp wr_fips123.cpp
    wr_globals.cpp wr_dict_mods.cpp control.cpp legal_names.cpp
    data_quality.cpp)
target_link_libraries(grass-sdts-out-metadata PRIVATE grass-fips123 grass-vect32 grass-dig-atts grass-gis grass-coorcnv)
target_include_directories(grass-sdts-out-metadata PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
target_folder(grass-sdts-out-metadata "Contributed/SDTS")

add_library(grass-sdts-out-geometry STATIC
    shuffle_dots.cpp struct_swap.cpp write_areas.cpp write_lines.cpp
    write_nodes.cpp write_atts.cpp write_coords.cpp polygon.cpp
    chk_inside.cpp debug.cpp)
target_link_libraries(grass-sdts-out-geometry PRIVATE grass-fips123 grass-vect32 grass-dig-atts grass-gis grass-coorcnv)
target_include_directories(grass-sdts-out-geometry PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
target_folder(grass-sdts-out-geometry "Contributed/SDTS")

add_executable(grass-v-out-sdts v.out.sdts.cpp)
target_link_libraries(grass-v-out-sdts PRIVATE
    grass-sdts-out-metadata grass-sdts-out-geometry grass-sdts-out-metadata grass-fips123 grass-vect32 grass-dig-atts grass-gis grass-coorcnv)
target_include_directories(grass-v-out-sdts PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-out-sdts PROPERTIES
    OUTPUT_NAME v.out.sdts
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-sdts "Contributed/SDTS")

grass_install_commands(contributed-sdts grass-v-out-sdts)
