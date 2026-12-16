add_executable(grass-i-target
    main.cpp
)
target_include_directories(grass-i-target PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-i-target PRIVATE grass-imagery grass-gis)
set_target_properties(grass-i-target PROPERTIES
    OUTPUT_NAME i.target
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-target "Imagery")
