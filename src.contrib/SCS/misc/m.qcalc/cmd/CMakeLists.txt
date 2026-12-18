add_executable(grass-m-qcalc main.cpp)
target_link_libraries(grass-m-qcalc PRIVATE  grass-gis)
target_include_directories(grass-m-qcalc PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-m-qcalc PROPERTIES
    OUTPUT_NAME m.qcalc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-qcalc "Contributed")

grass_install_commands(contributed-utilities grass-m-qcalc)
