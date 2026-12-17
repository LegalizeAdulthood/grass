add_executable(grass-i-rectify-inter main.cpp ask_wind.cpp)
target_link_libraries(grass-i-rectify-inter PRIVATE
    grass-imagery-rectify grass-imagery grass-vask grass-gis)
set_target_properties(grass-i-rectify-inter PROPERTIES
    OUTPUT_NAME i.rectify
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-rectify-inter "Imagery/Interactive")
