add_test(NAME grass-headless-raster-round-trip
    COMMAND "${CMAKE_COMMAND}"
        "-Dgisbase=${PROJECT_BINARY_DIR}"
        "-Dscratch=${CMAKE_CURRENT_BINARY_DIR}/raster round trip"
        "-Dgisenv=$<TARGET_FILE:grass-g-gisenv>"
        "-Dimporter=$<TARGET_FILE:grass-r-in-ascii>"
        "-Dexporter=$<TARGET_FILE:grass-r-out-ascii>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/round_trip.cmake")
