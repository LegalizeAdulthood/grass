add_executable(grass-arc-poly-permute permut.cpp)
set_target_properties(grass-arc-poly-permute PROPERTIES
    OUTPUT_NAME permut
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-arc-poly-permute "Vector")
