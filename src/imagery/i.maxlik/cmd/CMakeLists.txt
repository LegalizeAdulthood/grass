add_executable(grass-i-maxlik
    main.cpp
    open.cpp
    classify.cpp
    hist.cpp
    invert.cpp
)
target_include_directories(grass-i-maxlik PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-i-maxlik PRIVATE grass-imagery grass-gis grass-vask grass-gmath)
set_target_properties(grass-i-maxlik PROPERTIES
    OUTPUT_NAME i.maxlik
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-maxlik "Imagery")
