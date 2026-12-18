add_subdirectory(IOStream)
set(terrain_sources
    main.cc common.cc stats.cc fill.cc types.cc ccforest.cc nodata.cc
    plateau.cc direction.cc water.cc filldepr.cc grid.cc genericWindow.cc
    flow.cc sweep.cc weightWindow.cc)

foreach(variant IN ITEMS float short)
    set(target "grass-r-terraflow-${variant}")
    add_executable("${target}" ${terrain_sources})
    string(TOUPPER "${variant}" variant_define)
    target_compile_definitions("${target}" PRIVATE
        "ELEV_${variant_define}" NODATA_FIX _FILE_OFFSET_BITS=64)
    target_link_libraries("${target}" PRIVATE grass-terraflow-iostream grass-gis)

    set(command r.terraflow)
    if(variant STREQUAL "short")
        string(APPEND command .short)
    endif()
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "${command}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder("${target}" "Raster")
    grass_install_commands(raster-terraflow "${target}")
endforeach()
