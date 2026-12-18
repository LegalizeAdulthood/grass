add_subdirectory(init)
add_subdirectory(g.version)
add_subdirectory(g.gisenv)
add_subdirectory(manage)
add_subdirectory(g.filename)
add_subdirectory(g.findfile)
add_subdirectory(g.tempfile)
add_subdirectory(g.region)
add_subdirectory(g.ask)
add_subdirectory(g.pnmcomp)
add_subdirectory(g.parser)
add_subdirectory(g.mapsets)
add_subdirectory(g.access)
add_subdirectory(g.help)
add_subdirectory(g.setproj)

grass_install_commands(general-tools
    grass-g-ask grass-g-copy grass-g-filename grass-g-findfile grass-g-list
    grass-g-mapsets grass-g-parser grass-g-pnmcomp grass-g-rename grass-g-tempfile)
grass_install_interactive(general-tools
    grass-g-access grass-g-copy-inter grass-g-help grass-g-list-inter
    grass-g-mapsets-inter grass-g-region-inter grass-g-remove-inter
    grass-g-rename-inter grass-g-setproj)
grass_install_frontends(general-tools
    g.access g.copy g.help g.list g.mapsets g.region g.remove g.rename g.setproj)
grass_install_runtime(etc/lister general-tools
    grass-lister-cell grass-lister-dig grass-lister-site-lists)
