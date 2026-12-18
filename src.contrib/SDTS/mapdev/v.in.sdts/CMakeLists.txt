add_library(grass-sdts-in-catalog STATIC
    rd_fips123.cpp in_errors.cpp conv_bits.cpp fm_struct.cpp
    att_ff_info.cpp display_info.cpp dictionary.cpp manifolds.cpp
    attributes.cpp wr_attrs.cpp)
target_link_libraries(grass-sdts-in-catalog PRIVATE grass-fips123 grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-sdts-in-catalog PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(grass-sdts-in-catalog PRIVATE STIG)
target_folder(grass-sdts-in-catalog "Contributed/SDTS")

add_library(grass-sdts-in-geometry STATIC
    planar_nodes.cpp entity_pnts.cpp lines.cpp min_max.cpp
    rw_bdig.cpp polygon.cpp area_point.cpp composites.cpp
    get_center.cpp boundary.cpp mk_area_pnt.cpp)
target_link_libraries(grass-sdts-in-geometry PRIVATE grass-fips123 grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-sdts-in-geometry PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(grass-sdts-in-geometry PRIVATE STIG)
target_folder(grass-sdts-in-geometry "Contributed/SDTS")

add_executable(grass-v-in-sdts scripts.cpp v.in.sdts.cpp)
target_link_libraries(grass-v-in-sdts PRIVATE
    grass-sdts-in-catalog grass-sdts-in-geometry grass-sdts-in-catalog grass-fips123 grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-v-in-sdts PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-in-sdts PROPERTIES
    OUTPUT_NAME v.in.sdts
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_compile_definitions(grass-v-in-sdts PRIVATE STIG)
target_folder(grass-v-in-sdts "Contributed/SDTS")

grass_install_commands(contributed-sdts grass-v-in-sdts)
