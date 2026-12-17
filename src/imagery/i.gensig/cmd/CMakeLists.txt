add_executable(grass-i-gensig
    main.cpp get_train.cpp parse.cpp
    means.cpp covariance.cpp write_sig.cpp
    check.cpp can_invert.cpp copy.cpp eigen.cpp alloc.cpp)
target_link_libraries(grass-i-gensig PRIVATE grass-imagery-training grass-imagery grass-gis)
set_target_properties(grass-i-gensig PROPERTIES
    OUTPUT_NAME i.gensig
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-gensig "Imagery")
