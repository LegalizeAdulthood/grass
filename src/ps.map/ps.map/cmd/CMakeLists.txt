configure_file("${CMAKE_CURRENT_SOURCE_DIR}/prolog.ps"
               "${PROJECT_BINARY_DIR}/etc/paint/prolog.ps" COPYONLY)

add_library(grass-ps-map-printer OBJECT read_cfg.cpp makeprocs.cpp ps_header.cpp)
target_link_libraries(grass-ps-map-printer PRIVATE grass-gis)
target_folder(grass-ps-map-printer "Print")
