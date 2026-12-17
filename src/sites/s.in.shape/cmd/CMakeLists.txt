add_executable(grass-s-in-shape main.cpp)
target_link_libraries(grass-s-in-shape PRIVATE
    grass-site-dbf grass-site-file grass-gis grass-datetime)
set_target_properties(grass-s-in-shape PROPERTIES
    OUTPUT_NAME s.in.shape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-in-shape "Sites")
