add_library(grass-imagery-rectify-menu STATIC rectification_menu.cpp ask_wind.cpp)
target_link_libraries(grass-imagery-rectify-menu PUBLIC grass-imagery-rectify
                      PRIVATE grass-imagery grass-vask grass-gis)
target_include_directories(grass-imagery-rectify-menu PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-imagery-rectify-menu "Imagery/Interactive")

add_executable(grass-i-rectify-inter main.cpp)
target_link_libraries(grass-i-rectify-inter PRIVATE
    grass-imagery-rectify-menu grass-imagery grass-gis)
set_target_properties(grass-i-rectify-inter PROPERTIES
    OUTPUT_NAME i.rectify
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-rectify-inter "Imagery/Interactive")
