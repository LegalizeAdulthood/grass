if(TARGET grass-paint-applib)
    add_executable(grass-paint-pixel-test ptest.cpp)
    target_link_libraries(grass-paint-pixel-test PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-paint-pixel-test PROPERTIES
        OUTPUT_NAME pixel.test
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/paint$<0:>")
    target_folder(grass-paint-pixel-test "Paint/Diagnostics")
    add_executable(grass-paint-hres-test htest.cpp)
    target_link_libraries(grass-paint-hres-test PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-paint-hres-test PROPERTIES
        OUTPUT_NAME hres.test
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/paint$<0:>")
    target_folder(grass-paint-hres-test "Paint/Diagnostics")
    add_executable(grass-paint-vres-test vtest.cpp)
    target_link_libraries(grass-paint-vres-test PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-paint-vres-test PROPERTIES
        OUTPUT_NAME vres.test
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/paint$<0:>")
    target_folder(grass-paint-vres-test "Paint/Diagnostics")
    add_executable(grass-paint-char-test ctest.cpp)
    target_link_libraries(grass-paint-char-test PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-paint-char-test PROPERTIES
        OUTPUT_NAME char.test
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/paint$<0:>")
    target_folder(grass-paint-char-test "Paint/Diagnostics")
endif()
