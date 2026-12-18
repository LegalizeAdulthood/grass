function(grass_install_shell_script source destination)
    # g.parser checks this literal marker before resuming a script.
    set(ARGS_PARSED "@ARGS_PARSED@")
    get_filename_component(name "${source}" NAME)
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${destination}/${name}")
    configure_file("${source}" "${output}" @ONLY NEWLINE_STYLE UNIX)
    install(PROGRAMS "${output}" DESTINATION "${destination}" COMPONENT command-scripts)
endfunction()

foreach(script IN ITEMS g.manual g.mlist g.mremove g.projinfo)
    grass_install_shell_script("${script}/${script}" scripts)
endforeach()

foreach(script IN ITEMS
    i.image.mosaic/i.image.mosaic
    i.oif/i.oif
    i.spectral/i.spectral
    i.tasscap/i.tasscap.tm5
    i.tasscap/i.tasscap.tm7
    i.tm.dehaze/i.tm.dehaze
    ps.add.pagesize/ps.add.pagesize
    r.mpatch/r.mpatch
    r.out.bil/r.out.bil
    r.plane/r.plane
    r.reclass.area/r.reclass.area
    r.univar/r.univar.sh
    s.in.garmin.sh/s.in.garmin.sh
    s.reclass/s.reclass
    s.sv2svfit/s.sv2svfit
    v.cutter.attr/v.cutter.attr
    v.cutregion.sh/v.cutregion.sh
    v.in.garmin.sh/v.in.garmin.sh
    v.in.mapgen.sh/v.in.mapgen.sh
    v.line2area/v.area2line
    v.line2area/v.line2area
    v.plant/v.plant
    v.region.sh/v.region.sh
    v.xfig/fig2grass
    v.xfig/grass2fig
    v.xfig/v.out.xfig)
    grass_install_shell_script("${script}" scripts)
endforeach()
foreach(helper IN ITEMS i.oifcalc m.cutmatrix r.stddev)
    grass_install_shell_script("i.oif/${helper}" etc/i.oif)
endforeach()

find_program(GRASS_AWK NAMES awk REQUIRED)
set(site_grid_source "${CMAKE_CURRENT_SOURCE_DIR}/s.in.grid/s.in.grid.awk")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${site_grid_source}")
file(READ "${site_grid_source}" site_grid_awk)
file(CONFIGURE OUTPUT s.in.grid CONTENT "#!${GRASS_AWK} -f\n${site_grid_awk}" @ONLY
    NEWLINE_STYLE UNIX)
install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/s.in.grid" DESTINATION scripts
    COMPONENT command-scripts)
