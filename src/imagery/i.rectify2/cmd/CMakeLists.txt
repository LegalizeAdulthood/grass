add_library(grass-rectify-control-points STATIC crs.cpp)
target_link_libraries(grass-rectify-control-points PRIVATE grass-imagery grass-gis)
target_include_directories(grass-rectify-control-points PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-rectify-control-points "Imagery")
