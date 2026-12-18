add_subdirectory(private)
add_subdirectory(v.info)
add_subdirectory(v.in.ascii)
add_subdirectory(v.build)
add_subdirectory(v.support)
add_subdirectory(v.in.dlg)
add_subdirectory(v.out.dlg)
add_subdirectory(v.patch)
add_subdirectory(v.in.dlg2)
add_subdirectory(v.in.arc)
add_subdirectory(v.out.arc)
add_subdirectory(v.in.arc.poly)
add_subdirectory(v.in.atlas)
add_subdirectory(v.out.atlas)
add_subdirectory(v.in.dxf)
add_subdirectory(v.in.dxf3d)
add_subdirectory(v.out.dxf)
add_subdirectory(v.in.gshhs)
add_subdirectory(v.in.tig.basic)
add_subdirectory(v.in.tig.lndmk)
add_subdirectory(v.in.transects)
add_subdirectory(v.out.e00)
add_subdirectory(v.out.idrisi)
add_subdirectory(v.out.mif)
add_subdirectory(v.out.mapinfo)
add_subdirectory(v.out.moss)
add_subdirectory(v.export)
add_subdirectory(v.import)
add_subdirectory(v.split)
add_subdirectory(v.prune)
add_subdirectory(v.rmdup)
add_subdirectory(v.rm.dangles)
add_subdirectory(v.clean)
add_subdirectory(v.build.polylines)
add_subdirectory(v.spag)
add_subdirectory(v.cutter)
add_subdirectory(v.extract)
add_subdirectory(v.reclass)
add_subdirectory(v.db.reclass)
add_subdirectory(v.alabel)
add_subdirectory(v.llabel)
add_subdirectory(v.label)
add_subdirectory(v.cadlabel)
add_subdirectory(v.mkgrid)
add_subdirectory(v.mkquads)
add_subdirectory(v.random)
add_subdirectory(v.proj)
add_subdirectory(v.transform)
add_subdirectory(v.from.3)
add_subdirectory(v.timestamp)
add_subdirectory(v.apply.census)
add_subdirectory(v.stats)
add_subdirectory(v.distance)
add_subdirectory(v.what)
add_subdirectory(v.bubble)
add_subdirectory(v.to.sites)
add_subdirectory(v.to.rast)
add_subdirectory(v.to.db)
add_subdirectory(v.autocorr)
add_subdirectory(v.surf.rst)

if(GRASS_BUILD_VECTOR_SHAPE)
    find_package(shapelib CONFIG REQUIRED)
    add_subdirectory(v.in.shape)
    add_subdirectory(v.out.shape)
    grass_install_command_provider(shapelib::shp vector-shape
        grass-v-in-shape grass-v-out-shape)
endif()
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(v.area)
endif()

grass_install_commands(vector-edit
    grass-v-patch grass-v-split grass-v-prune grass-v-rmdup grass-v-rm-dangles
    grass-v-clean grass-v-build-polylines grass-v-spag grass-v-cutter
    grass-v-extract grass-v-reclass)

grass_install_commands(vector-utilities
    grass-v-alabel grass-v-apply-census grass-v-autocorr grass-v-bubble
    grass-v-cadlabel grass-v-db-reclass grass-v-distance grass-v-in-arc
    grass-v-in-arc-poly grass-v-in-atlas grass-v-in-dxf grass-v-in-dxf3d
    grass-v-in-gshhs grass-v-in-tig-basic grass-v-in-tig-lndmk grass-v-in-transects
    grass-v-label grass-v-llabel grass-v-mkgrid grass-v-mkquads grass-v-out-arc
    grass-v-out-atlas grass-v-out-dxf grass-v-out-e00 grass-v-out-idrisi grass-v-out-mif
    grass-v-proj grass-v-random grass-v-stats grass-v-surf-rst grass-v-timestamp
    grass-v-to-db grass-v-to-rast grass-v-to-sites grass-v-transform grass-v-what)
grass_install_interactive(vector-utilities
    grass-v-in-arc-inter grass-v-mkgrid-inter grass-v-out-mapinfo
    grass-v-out-moss grass-v-reclass-inter)
grass_install_frontends(vector-utilities
    v.in.arc v.mkgrid v.out.mapinfo v.out.moss v.reclass)
grass_install_runtime(etc vector-utilities
    grass-arc-poly-extract grass-arc-poly-permute grass-v-from-3)
install(FILES "${PROJECT_BINARY_DIR}/etc/census.docs/stf1_id"
    "${PROJECT_BINARY_DIR}/etc/census.docs/stf1_matrix"
    "${PROJECT_BINARY_DIR}/etc/census.docs/stf1_sumlev"
    "${PROJECT_BINARY_DIR}/etc/census.docs/pl94_matrix"
    DESTINATION etc/census.docs COMPONENT vector-utilities)
install(PROGRAMS "${PROJECT_BINARY_DIR}/scripts/v.in.dxf3d.sh"
    DESTINATION scripts COMPONENT vector-utilities)

grass_install_interactive(vector-interchange
    grass-v-export grass-v-extract-inter grass-v-import grass-v-prune-inter)
grass_install_frontends(vector-interchange v.export v.extract v.import v.prune)
