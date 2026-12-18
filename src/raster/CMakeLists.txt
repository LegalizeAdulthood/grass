add_subdirectory(r.mapcalc3)
add_subdirectory(r.in.ascii)
add_subdirectory(r.out.ascii)
add_subdirectory(r.binfer)
add_subdirectory(r.combine)
add_subdirectory(r.weight)
add_subdirectory(r.reclass)
add_subdirectory(r.in.arc)
add_subdirectory(r.out.arc)
add_subdirectory(r.info)
add_subdirectory(r.describe)
add_subdirectory(r.stats)
add_subdirectory(r.resample)
add_subdirectory(r.patch)
add_subdirectory(r.cats)
add_subdirectory(r.colors)
add_subdirectory(r.compress)
add_subdirectory(r.null)
add_subdirectory(r.quant)
add_subdirectory(r.region)
add_subdirectory(r.report)
add_subdirectory(r.support)
add_subdirectory(r.timestamp)
add_subdirectory(r.in.bin)
add_subdirectory(r.out.bin)
add_subdirectory(r.in.doq)
add_subdirectory(r.in.dted)
if(GRASS_BUILD_GDAL)
    add_subdirectory(r.in.gdal)
    add_subdirectory(r.out.gdal)
endif()
add_subdirectory(r.in.gridatb)
add_subdirectory(r.out.gridatb)
add_subdirectory(r.in.ll)
add_subdirectory(r.in.mat)
add_subdirectory(r.out.mat)
add_subdirectory(r.in.pbm)
add_subdirectory(r.in.pgm)
if(GRASS_BUILD_RASTER_PNG)
    find_package(PNG REQUIRED)
    add_subdirectory(r.in.png)
    add_subdirectory(r.out.png)
endif()
add_subdirectory(r.in.poly)
add_subdirectory(r.in.ppm)
add_subdirectory(r.out.ppm3)
if(GRASS_BUILD_RASTER_SHAPE)
    add_subdirectory(r.in.shape)
endif()
add_subdirectory(r.in.sunrast)
if(GRASS_BUILD_RASTER_TIFF)
    add_subdirectory(r.tiff)
endif()
add_subdirectory(r.out.pov)
add_subdirectory(r.out.ppm)
add_subdirectory(r.out.tga)
add_subdirectory(r.out.xyz)
add_subdirectory(r.recode)
add_subdirectory(r.out.mpeg)
add_subdirectory(r.average)
add_subdirectory(r.median)
add_subdirectory(r.mode)
add_subdirectory(r.statistics)
add_subdirectory(r.series)
add_subdirectory(r.cross)
add_subdirectory(r.covar)
add_subdirectory(r.univar2)
add_subdirectory(r.coin)
add_subdirectory(r.kappa)
add_subdirectory(r.sum)
add_subdirectory(r.volume)
add_subdirectory(r.clump)
add_subdirectory(r.texture)
add_subdirectory(r.grow)
add_subdirectory(r.grow2)
add_subdirectory(r.circle)
add_subdirectory(r.bilinear)
add_subdirectory(r.buffer)
add_subdirectory(r.rescale)
add_subdirectory(r.rescale.eq)
add_subdirectory(r.neighbors)
add_subdirectory(r.mfilter)
add_subdirectory(r.profile)
add_subdirectory(r.transect)
add_subdirectory(r.thin)
add_subdirectory(r.what)
add_subdirectory(r.to.sites)
add_subdirectory(r.mask.points)
add_subdirectory(r.random)
add_subdirectory(r.random.cells)
add_subdirectory(r.random.surface)
add_subdirectory(r.surf.gauss)
add_subdirectory(r.surf.random)
if(GRASS_BUILD_FFTW)
    add_subdirectory(r.surf.fractal)
endif()
add_subdirectory(r.surf.idw)
add_subdirectory(r.surf.idw2)
add_subdirectory(r.surf.contour)
add_subdirectory(r.surf.area)
add_subdirectory(r.resamp.rst)
add_subdirectory(r.contour)
add_subdirectory(r.line)
add_subdirectory(r.poly)
add_subdirectory(r.proj)
add_subdirectory(r.slope.aspect)
add_subdirectory(r.sunmask)
add_subdirectory(r.composite)
add_subdirectory(r.his)
add_subdirectory(r.colors.paint)
add_subdirectory(r.param.scale)
add_subdirectory(r.los)
add_subdirectory(r.fill.dir)
add_subdirectory(r.cost)
add_subdirectory(r.drain)
add_subdirectory(r.sun)
add_subdirectory(r.basins.fill)
add_subdirectory(r.flow)
add_subdirectory(r.watershed)
add_subdirectory(r.flowmd)
add_subdirectory(r.water.outlet)
add_subdirectory(r.topidx)
add_subdirectory(r.weight2)
add_subdirectory(r.infer)
add_subdirectory(r.topmodel)
add_subdirectory(wildfire)
add_subdirectory(r.le)
add_subdirectory(r.digit)

# Install only the commands built by the selected feature configuration.
foreach(command IN ITEMS
    grass-le-bmif-to-cell grass-le-poly-to-bmif grass-r-average
    grass-r-basins-fill grass-r-bilinear grass-r-buffer grass-r-cats
    grass-r-circle grass-r-clump grass-r-coin grass-r-colors
    grass-r-colors-paint grass-r-composite grass-r-compress grass-r-contour
    grass-r-cost grass-r-covar grass-r-cross grass-r-describe grass-r-drain
    grass-r-fill-dir grass-r-flow grass-r-flowmd grass-r-grow grass-r-grow2
    grass-r-his grass-r-in-arc grass-r-in-ascii grass-r-in-bin grass-r-in-doq
    grass-r-in-dted grass-r-in-gridatb grass-r-in-ll grass-r-in-mat
    grass-r-in-pbm grass-r-in-pgm grass-r-in-poly grass-r-in-ppm
    grass-r-in-shape grass-r-in-sunrast grass-r-infer grass-r-info
    grass-r-kappa grass-r-le-patch grass-r-le-pixel grass-r-line grass-r-los
    grass-r-mask-points grass-r-median grass-r-mfilter grass-r-mode
    grass-r-neighbors grass-r-null grass-r-out-arc grass-r-out-ascii
    grass-r-out-bin grass-r-out-gridatb grass-r-out-mat grass-r-out-mpeg
    grass-r-out-pov grass-r-out-ppm grass-r-out-ppm3 grass-r-out-tga
    grass-r-out-xyz grass-r-param-scale grass-r-patch grass-r-poly
    grass-r-profile grass-r-proj grass-r-quant grass-r-random
    grass-r-random-cells grass-r-random-surface grass-r-recode grass-r-region
    grass-r-report grass-r-resamp-rst grass-r-resample grass-r-rescale
    grass-r-rescale-eq grass-r-ros grass-r-series grass-r-slope-aspect
    grass-r-spread grass-r-spreadpath grass-r-statistics grass-r-stats
    grass-r-sum grass-r-sun grass-r-sunmask grass-r-support grass-r-surf-area
    grass-r-surf-contour grass-r-surf-gauss grass-r-surf-idw grass-r-surf-idw2
    grass-r-surf-random grass-r-texture grass-r-thin grass-r-timestamp
    grass-r-to-sites grass-r-topidx grass-r-topmodel grass-r-transect
    grass-r-univar grass-r-volume grass-r-water-outlet grass-r-watershed
    grass-r-weight2 grass-r-what)
    if(TARGET "${command}")
        grass_install_commands(raster-tools "${command}")
    endif()
endforeach()

if(TARGET grass-r-digit)
    grass_install_interactive(raster-tools grass-r-digit)
    grass_install_frontends(raster-tools r.digit)
endif()
if(TARGET grass-r-le-setup)
    grass_install_interactive(raster-tools grass-r-le-setup)
    grass_install_frontends(raster-tools r.le.setup)
endif()
if(TARGET grass-r-le-trace)
    grass_install_interactive(raster-tools grass-r-le-trace)
    grass_install_frontends(raster-tools r.le.trace)
endif()

grass_install_interactive(raster-tools
    grass-r-average-inter grass-r-buffer-inter grass-r-compress-inter
    grass-r-grow-inter grass-r-info-inter grass-r-mask-inter
    grass-r-median-inter grass-r-mode-inter grass-r-neighbors-inter
    grass-r-reclass-inter grass-r-report-inter grass-r-rescale-inter
    grass-r-support-inter grass-r-watershed-inter)
grass_install_frontends(raster-tools
    r.average r.buffer r.compress r.grow r.info r.mask r.median r.mode
    r.neighbors r.reclass r.report r.rescale r.support r.watershed)

grass_install_runtime(etc/water raster-tools grass-r-watershed-ram grass-r-watershed-seg)
grass_install_runtime(etc raster-tools grass-modhead grass-modhist grass-modcolr)

if(TARGET grass-r-avgstats)
    install(PROGRAMS "${PROJECT_BINARY_DIR}/scripts/r.avgstats"
        DESTINATION scripts COMPONENT raster-tools)
endif()
