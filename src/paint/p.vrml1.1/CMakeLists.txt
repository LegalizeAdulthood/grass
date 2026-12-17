add_executable(grass-p-vrml main.cpp vrml.cpp put_view.cpp put_grid.cpp)
target_link_libraries(grass-p-vrml PRIVATE grass-gis)
set_target_properties(grass-p-vrml PROPERTIES
    OUTPUT_NAME p.vrml
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-p-vrml "Paint")
install(TARGETS grass-p-vrml RUNTIME DESTINATION cmd COMPONENT vrml)
