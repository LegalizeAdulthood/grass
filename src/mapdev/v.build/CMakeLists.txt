add_library(grass-vector-build STATIC
    area.cpp atts_file.cpp init_plus_s.cpp find_nodes.cpp
    import_line.cpp isle.cpp labels.cpp open_files.cpp read_digit.cpp)
target_include_directories(grass-vector-build PRIVATE
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
target_link_libraries(grass-vector-build PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-vector-build "Vector")

add_executable(grass-v-build main.cpp)
target_link_libraries(grass-v-build PRIVATE
    grass-vector-build grass-vect32 grass-dig-atts grass-gis)

add_executable(grass-v-asc-plus b_a_plus.cpp ascii_io.cpp write_ascii.cpp)
target_link_libraries(grass-v-asc-plus PRIVATE grass-vect32 grass-gis)

set_target_properties(grass-v-build PROPERTIES OUTPUT_NAME v.build)
set_target_properties(grass-v-asc-plus PROPERTIES OUTPUT_NAME b.a.plus)
foreach(target IN ITEMS grass-v-build grass-v-asc-plus)
    target_include_directories("${target}" PRIVATE
        "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
    set_target_properties("${target}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
    target_folder("${target}" "Vector")
endforeach()

install(TARGETS grass-v-build grass-v-asc-plus
    RUNTIME DESTINATION etc COMPONENT vector-core)
