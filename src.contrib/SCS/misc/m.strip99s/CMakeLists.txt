add_executable(grass-m-strip99s m.strip99s.cpp)
target_link_libraries(grass-m-strip99s PRIVATE grass-gis)
set_target_properties(grass-m-strip99s PROPERTIES
    OUTPUT_NAME m.strip99s
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-strip99s "Miscellaneous/Contributed")

grass_install_commands(contributed-utilities grass-m-strip99s)
