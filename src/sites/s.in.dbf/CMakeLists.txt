add_executable(grass-s-in-dbf main.cpp)
target_link_libraries(grass-s-in-dbf PRIVATE grass-site-dbf grass-site-file grass-gis)
set_target_properties(grass-s-in-dbf PROPERTIES
    OUTPUT_NAME s.in.dbf
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-in-dbf "Sites")
