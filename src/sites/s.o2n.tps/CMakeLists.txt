add_executable(grass-s-o2n-tps convert.cpp)
target_link_libraries(grass-s-o2n-tps PRIVATE grass-site-file grass-gis)
set_target_properties(grass-s-o2n-tps PROPERTIES
    OUTPUT_NAME s.o2n.tps
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-s-o2n-tps "Sites")
