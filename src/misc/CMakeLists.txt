add_subdirectory(m.cogo)

add_library(grass-geocentric-options STATIC geocentric_options.cpp)
target_include_directories(grass-geocentric-options PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-geocentric-options PRIVATE grass-gis)
target_folder(grass-geocentric-options "Miscellaneous")

add_subdirectory(m.ll2gc)
add_subdirectory(m.gc2ll)
add_subdirectory(m.flip)
add_subdirectory(m.kappa)

add_library(grass-utm-stream STATIC utm_stream.cpp)
target_link_libraries(grass-utm-stream PRIVATE grass-geocentric-options grass-coorcnv grass-gis)
target_include_directories(grass-utm-stream
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-utm-stream "Miscellaneous")
add_subdirectory(m.ll2u)
add_subdirectory(m.u2ll)
add_subdirectory(m.datum.shift)
add_subdirectory(m.region.ll)
add_subdirectory(m.proj2)
add_subdirectory(m.tiger.region)
add_subdirectory(m.dem.examine)

add_library(grass-rotate-elevation STATIC rotate_elevation.cpp)
target_include_directories(grass-rotate-elevation
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-rotate-elevation "Miscellaneous")
add_subdirectory(m.dem.extract)

add_library(grass-dted-records STATIC dted_records.cpp)
target_include_directories(grass-dted-records PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-dted-records PRIVATE grass-imagery)
target_folder(grass-dted-records "Miscellaneous")
add_subdirectory(m.dted.examine)
add_subdirectory(m.dted.extract)
add_subdirectory(m.in.e00)
add_subdirectory(m.examine.tape)
add_subdirectory(m.dmaUSGSread)
add_subdirectory(m.in.stf1.tape)
add_subdirectory(m.lulc.read)
add_subdirectory(m.lulc.USGS)
add_subdirectory(m.rot90)
add_subdirectory(m.ipf)
add_subdirectory(m.svfit)

grass_install_commands(misc-utilities
    grass-m-cogo grass-m-datum-shift grass-m-dma-usgs-read grass-m-dted-examine
    grass-m-dted-extract grass-m-flip grass-m-gc2ll grass-m-in-e00
    grass-m-in-stf1-tape grass-m-ipf grass-m-kappa grass-m-ll2gc grass-m-ll2u
    grass-m-lulc-read grass-m-lulc-usgs grass-m-region-ll grass-m-rot90
    grass-m-svfit grass-m-tiger-region grass-m-u2ll)
grass_install_interactive(misc-utilities grass-m-examine-tape)
grass_install_frontends(misc-utilities m.examine.tape)
