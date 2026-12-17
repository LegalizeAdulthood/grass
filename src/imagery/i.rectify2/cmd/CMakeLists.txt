add_library(grass-rectify-control-points STATIC crs.cpp)
target_link_libraries(grass-rectify-control-points PRIVATE grass-imagery grass-gis)
target_include_directories(grass-rectify-control-points PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-rectify-control-points "Imagery")

add_library(grass-imagery-rectify STATIC rectification.cpp)
target_link_libraries(grass-imagery-rectify PRIVATE
    grass-rectify-control-points grass-imagery grass-gis)
target_include_directories(grass-imagery-rectify PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-imagery-rectify "Imagery")

add_executable(grass-i-rectify main.cpp)
target_link_libraries(grass-i-rectify PRIVATE grass-imagery-rectify grass-imagery grass-gis)
set_target_properties(grass-i-rectify PROPERTIES
    OUTPUT_NAME i.rectify
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-rectify "Imagery")
