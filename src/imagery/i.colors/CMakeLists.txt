add_executable(grass-i-colors
    main.cpp bars.cpp colors.cpp driver.cpp graphics.cpp image.cpp input.cpp
    info.cpp mouse.cpp title.cpp)
target_link_libraries(grass-i-colors PRIVATE
    grass-imagery grass-d grass-display grass-raster grass-gis grass-vask grass-gmath)
set_target_properties(grass-i-colors PROPERTIES
    OUTPUT_NAME i.colors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-colors "Imagery")
