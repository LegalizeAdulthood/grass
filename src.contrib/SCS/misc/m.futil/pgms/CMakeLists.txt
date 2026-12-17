add_executable(grass-futil-merge merge.cpp)
set_target_properties(grass-futil-merge PROPERTIES
    OUTPUT_NAME merge
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-futil-merge "Contributed")
