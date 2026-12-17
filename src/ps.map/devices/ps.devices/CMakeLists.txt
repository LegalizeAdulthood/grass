set(ps_device_profiles a0 a1 a2 a3 a4 us-legal us-letter us-tabloid)
foreach(profile IN LISTS ps_device_profiles)
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/${profile}"
                   "${PROJECT_BINARY_DIR}/etc/paint/ps.devices/${profile}" COPYONLY)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/${profile}"
        DESTINATION etc/paint/ps.devices COMPONENT postscript)
endforeach()
