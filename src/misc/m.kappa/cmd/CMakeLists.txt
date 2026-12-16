add_executable(grass-m-kappa main.cpp calc_kappa.cpp prt_hdr.cpp readin_data.cpp)
target_link_libraries(grass-m-kappa PRIVATE grass-gis)
set_target_properties(grass-m-kappa PROPERTIES
    OUTPUT_NAME m.kappa
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-kappa "Miscellaneous")
