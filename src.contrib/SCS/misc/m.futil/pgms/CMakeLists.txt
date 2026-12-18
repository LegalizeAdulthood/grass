add_executable(grass-futil-merge merge.cpp)
set_target_properties(grass-futil-merge PROPERTIES
    OUTPUT_NAME merge
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-futil-merge "Contributed")

add_executable(grass-futil-rearng rearng.cpp)
set_target_properties(grass-futil-rearng PROPERTIES
    OUTPUT_NAME rearng
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-futil-rearng "Contributed")

add_executable(grass-futil-rewrite rewrite.cpp)
set_target_properties(grass-futil-rewrite PROPERTIES
    OUTPUT_NAME rewrite
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-futil-rewrite "Contributed")

grass_install_runtime(etc contributed-utilities
    grass-futil-merge grass-futil-rearng grass-futil-rewrite)
