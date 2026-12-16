add_library(grass-scs-export-projection STATIC export_projection.cpp)
target_include_directories(grass-scs-export-projection
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-scs-export-projection PRIVATE grass-gis grass-proj)
target_folder(grass-scs-export-projection "Vector")

add_subdirectory(dig_dlg)
add_subdirectory(dig_gef)
