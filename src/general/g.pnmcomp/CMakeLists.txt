add_executable(grass-g-pnmcomp main.cpp)
target_link_libraries(grass-g-pnmcomp PRIVATE grass-gis)
set_target_properties(grass-g-pnmcomp PROPERTIES
    OUTPUT_NAME g.pnmcomp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-pnmcomp "General")
