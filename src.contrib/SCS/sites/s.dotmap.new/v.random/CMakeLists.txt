add_executable(grass-v-random-scs main.cpp do_dot.cpp put_dots.cpp find_area.cpp)
target_link_libraries(grass-v-random-scs PRIVATE grass-vect32 grass-gis)
target_include_directories(grass-v-random-scs PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-random-scs PROPERTIES
    OUTPUT_NAME v.random.scs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-random-scs "Contributed")

grass_install_commands(contributed-utilities grass-v-random-scs)
