add_library(grass-sdts-in-catalog STATIC
    rd_fips123.cpp in_errors.cpp conv_bits.cpp fm_struct.cpp
    att_ff_info.cpp display_info.cpp dictionary.cpp manifolds.cpp
    attributes.cpp wr_attrs.cpp)
target_link_libraries(grass-sdts-in-catalog PRIVATE grass-fips123 grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-sdts-in-catalog PRIVATE "${PROJECT_SOURCE_DIR}/src/include/vect" "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(grass-sdts-in-catalog PRIVATE STIG)
target_folder(grass-sdts-in-catalog "Contributed/SDTS")
