add_executable(grass-i-cluster
    main.cpp
    checkpt.cpp
    print1.cpp
    print2.cpp
    print3.cpp
    print4.cpp
    print5.cpp
    print6.cpp
    open_files.cpp
    timer.cpp
)
target_include_directories(grass-i-cluster PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-i-cluster PRIVATE grass-imagery grass-gis grass-gmath)
set_target_properties(grass-i-cluster PROPERTIES
    OUTPUT_NAME i.cluster
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-cluster "Imagery")
