add_executable(grass-r-reclass-scs main.cpp)
target_include_directories(grass-r-reclass-scs PRIVATE
    "${PROJECT_SOURCE_DIR}/src/raster/r.reclass/cmd")
target_link_libraries(grass-r-reclass-scs PRIVATE grass-r-reclass-rules)
set_target_properties(grass-r-reclass-scs PROPERTIES
    OUTPUT_NAME r.reclass.scs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-reclass-scs "Raster/Contributed")

grass_install_interactive(contributed-raster grass-r-reclass-scs)
grass_install_frontends(contributed-raster r.reclass.scs)
