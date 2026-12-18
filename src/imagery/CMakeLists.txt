add_subdirectory(private)
add_subdirectory(i.group)
add_subdirectory(i.find)
add_subdirectory(i.cluster)
add_subdirectory(i.maxlik)
add_subdirectory(i.pca)
add_subdirectory(i.target)
add_subdirectory(i.rgb.his)
add_subdirectory(i.cca)
add_subdirectory(i.gensig)
add_subdirectory(i.gensigset)
add_subdirectory(i.smap)
add_subdirectory(i.rectify2)
add_subdirectory(i.ortho.photo)
add_subdirectory(i.composite)
add_subdirectory(i.quantize)
add_subdirectory(i.in.erdas)
add_subdirectory(i.out.erdas)
add_subdirectory(i.tape.mss.h)
add_subdirectory(i.tape.mss)
add_subdirectory(i.tape.other)
add_subdirectory(i.tape.spot)
add_subdirectory(i.tape.tm)
add_subdirectory(i.tape.tm.fast)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(i.ask)
endif()
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(i.colors)
endif()
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(i.class)
endif()
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(i.points)
endif()
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_subdirectory(i.vpoints)
endif()

grass_install_commands(imagery-classify
    grass-i-cluster grass-i-gensig grass-i-gensigset grass-i-maxlik grass-i-smap)
grass_install_interactive(imagery-classify
    grass-i-gensig-inter grass-i-gensigset-inter grass-i-smap-inter)
grass_install_frontends(imagery-classify i.gensig i.gensigset i.smap)

grass_install_commands(imagery-utilities
    grass-i-cca grass-i-in-erdas grass-i-out-erdas grass-i-pca grass-i-rectify
    grass-i-rgb-his grass-i-his-rgb grass-i-target grass-i-tape-mss-header
    grass-i-tape-tm-fast)
grass_install_interactive(imagery-utilities
    grass-i-composite grass-i-ortho-photo grass-i-quantize grass-i-rectify-inter
    grass-i-target-inter grass-i-tape-mss grass-i-tape-other grass-i-tape-spot
    grass-i-tape-tm grass-i-tape-tm-fast-inter)
grass_install_frontends(imagery-utilities
    i.composite i.ortho.photo i.quantize i.rectify i.target
    i.tape.mss i.tape.other i.tape.spot i.tape.tm i.tape.tm.fast)
grass_install_runtime(etc/imagery imagery-utilities
    grass-photo-camera grass-photo-elev grass-photo-init grass-photo-rectify
    grass-photo-target)
if(TARGET grass-photo-2image)
    grass_install_runtime(etc/imagery imagery-utilities grass-photo-2image)
endif()
if(TARGET grass-photo-2target)
    grass_install_runtime(etc/imagery imagery-utilities grass-photo-2target)
endif()
