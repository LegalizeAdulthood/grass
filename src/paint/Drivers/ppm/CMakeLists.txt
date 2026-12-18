add_executable(grass-paint-ppm-driver
    main.cpp alpha.cpp color.cpp data.cpp finish.cpp init.cpp
    npixels.cpp pictsize.cpp raster.cpp rle.cpp text.cpp)
target_link_libraries(grass-paint-ppm-driver PRIVATE grass-paint-driver)
set_target_properties(grass-paint-ppm-driver PROPERTIES OUTPUT_NAME ppm)
target_folder(grass-paint-ppm-driver "Paint")

grass_install_runtime(etc/paint/driver print-tools grass-paint-ppm-driver)
configure_file(DRIVER.sh driver-script/ppm @ONLY NEWLINE_STYLE UNIX)
install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/driver-script/ppm"
    DESTINATION etc/paint/driver.sh COMPONENT print-tools)
