include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-v-in-ascii v.a_b_dig.cpp asc_to_bin.cpp)
target_process_features(grass-v-in-ascii)

add_executable(grass-v-out-ascii v.b_a_dig.cpp bin_to_asc.cpp)

foreach(command IN ITEMS v-in-ascii v-out-ascii)
    set(target "grass-${command}")
    target_link_libraries("${target}" PRIVATE grass-vect32 grass-gis)
    string(REPLACE "-" "." program "${command}")
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "${program}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder("${target}" "Vector")
endforeach()

grass_install_commands(vector-ascii grass-v-in-ascii grass-v-out-ascii)
