function(grass_install_shell_script source destination)
    # g.parser checks this literal marker before resuming a script.
    set(ARGS_PARSED "@ARGS_PARSED@")
    get_filename_component(name "${source}" NAME)
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${destination}/${name}")
    if(ARGN)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source}")
        file(READ "${source}" content)
        string(REGEX REPLACE "^#![^\n]*" "#!${ARGN}" content "${content}")
        file(CONFIGURE OUTPUT "${output}" CONTENT "${content}" @ONLY NEWLINE_STYLE UNIX)
    else()
        configure_file("${source}" "${output}" @ONLY NEWLINE_STYLE UNIX)
    endif()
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

foreach(script IN ITEMS blend hsv.rgb rgb.hsv shade.clr shade.rel split)
    grass_install_shell_script("../shells/${script}.sh" scripts "/bin/sh")
endforeach()

find_program(GRASS_BASH NAMES bash)
if(GRASS_BASH)
    foreach(script IN ITEMS
        r.fillnulls/r.fillnulls
        s.in.atkisdgm/s.in.atkisdgm
        s.in.atkisdgm/s.in.atkisktb)
        grass_install_shell_script("${script}" scripts "${GRASS_BASH}")
    endforeach()
endif()

find_program(GRASS_CSH NAMES csh tcsh)
if(GRASS_CSH)
    foreach(script IN ITEMS
        i.tasscap/i.tasscap.tm4
        r.edge.dig/r.edge.dig
        r.regression.line/r.regression.line)
        grass_install_shell_script("${script}" scripts "${GRASS_CSH} -f")
    endforeach()
endif()

find_package(Perl QUIET)
if(PERL_FOUND)
    grass_install_shell_script(g.html2man/g.html2man scripts "${PERL_EXECUTABLE}")
endif()

find_program(GRASS_RMAN NAMES rman)
if(GRASS_RMAN)
    grass_install_shell_script(g.man2html/g.man2html scripts)
endif()
