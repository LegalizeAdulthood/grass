find_package(TIFF REQUIRED)

foreach(direction IN ITEMS in out)
    set(target "grass-r-${direction}-tiff")
    add_executable("${target}" "r.${direction}.tiff.cpp")
    target_include_directories("${target}" PRIVATE "${PROJECT_BINARY_DIR}/include")
    target_link_libraries("${target}" PRIVATE grass-gis TIFF::TIFF)
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "r.${direction}.tiff"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder("${target}" "Raster")
endforeach()

grass_install_commands(raster-tiff grass-r-in-tiff grass-r-out-tiff)
grass_install_command_provider(TIFF::TIFF raster-tiff grass-r-in-tiff grass-r-out-tiff)
