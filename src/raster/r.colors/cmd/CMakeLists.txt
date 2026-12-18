add_executable(grass-r-colors main.cpp eq.cpp log.cpp rules.cpp)
target_include_directories(grass-r-colors PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-colors PRIVATE grass-gis)
set_target_properties(grass-r-colors PROPERTIES
    OUTPUT_NAME r.colors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-colors "Raster")

foreach(table IN ITEMS aspect bcyr byg byr elevation evi grey gyr rainbow ramp
        ryg slope srtm terrain wave)
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/${table}"
        "${PROJECT_BINARY_DIR}/etc/colors/${table}" COPYONLY)
    install(FILES "${PROJECT_BINARY_DIR}/etc/colors/${table}"
        DESTINATION etc/colors COMPONENT raster-tools)
endforeach()
