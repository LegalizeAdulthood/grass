add_executable(grass-arc-poly-extract in_arc.cpp)
set_target_properties(grass-arc-poly-extract PROPERTIES
    OUTPUT_NAME in_arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-arc-poly-extract "Vector")
