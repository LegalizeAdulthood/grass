if(TARGET grass-paint-applib)
    add_executable(grass-p-ppm
        color.cpp header.cpp main.cpp nextword.cpp paint.cpp readcolors.cpp xalloc.cpp)
    target_link_libraries(grass-p-ppm PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-p-ppm PROPERTIES
        OUTPUT_NAME p.ppm
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-p-ppm "Paint")
    grass_install_commands(print-tools grass-p-ppm)
endif()
