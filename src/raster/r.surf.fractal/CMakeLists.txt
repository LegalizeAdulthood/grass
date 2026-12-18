add_executable(grass-r-surf-fractal
    main.cpp interface.cpp process.cpp spec_syn.cpp write_rast.cpp)
target_link_libraries(grass-r-surf-fractal PRIVATE grass-gis grass-gmath)
set_target_properties(grass-r-surf-fractal PROPERTIES
    OUTPUT_NAME r.surf.fractal
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-fractal "Raster")
grass_install_commands(raster-fourier grass-r-surf-fractal)
