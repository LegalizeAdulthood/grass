add_executable(grass-g-setproj main.cpp get_deg.cpp get_num.cpp get_stp.cpp get_datum.cpp)
target_include_directories(grass-g-setproj PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../libes/gis/private")
target_link_libraries(grass-g-setproj PRIVATE grass-gis)
set_target_properties(grass-g-setproj PROPERTIES
    OUTPUT_NAME g.setproj
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-g-setproj "General/Interactive")

foreach(table IN ITEMS ellipse.table datum.table datumtransform.table projections FIPS.code state27 state83)
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../../libes/gis/${table}"
        "${PROJECT_BINARY_DIR}/etc/${table}" COPYONLY)
endforeach()
