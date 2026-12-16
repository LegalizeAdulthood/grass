add_executable(grass-i-pca
    main.cpp
)
target_include_directories(grass-i-pca PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-i-pca PRIVATE grass-gmath grass-gis)
set_target_properties(grass-i-pca PROPERTIES
    OUTPUT_NAME i.pca
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-pca "Imagery")
