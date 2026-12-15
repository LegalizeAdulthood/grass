find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

bison_target(MapcalcParser mapcalc.y
    "${CMAKE_CURRENT_BINARY_DIR}/y.tab.cpp"
    DEFINES_FILE "${CMAKE_CURRENT_BINARY_DIR}/y.tab.h")
# Flex expects UNIX line endings in its specification.
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/mapcalc.l"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/mapcalc.l" NEWLINE_STYLE UNIX)
flex_target(MapcalcScanner "${CMAKE_CURRENT_BINARY_DIR}/mapcalc.l"
    "${CMAKE_CURRENT_BINARY_DIR}/lex.yy.cpp")
add_flex_bison_dependency(MapcalcScanner MapcalcParser)

include(CheckCXXSymbolExists)
check_cxx_symbol_exists(sigaction signal.h HAVE_SIGACTION)
check_cxx_symbol_exists(drand48 stdlib.h HAVE_DRAND48)

add_executable(grass-r-mapcalc
    ${BISON_MapcalcParser_OUTPUTS}
    ${FLEX_MapcalcScanner_OUTPUTS}
    evaluate.cpp
    expression.cpp
    function.cpp
    check.cpp
    main.cpp
    xabs.cpp
    xadd.cpp
    xand.cpp
    xatan.cpp
    xcos.cpp
    xdiv.cpp
    xdouble.cpp
    xeq.cpp
    xeval.cpp
    xexp.cpp
    xfloat.cpp
    xge.cpp
    xgraph.cpp
    xgt.cpp
    xif.cpp
    xint.cpp
    xisnull.cpp
    xle.cpp
    xlog.cpp
    xlt.cpp
    xmax.cpp
    xmedian.cpp
    xmin.cpp
    xmod.cpp
    xmode.cpp
    xmul.cpp
    xne.cpp
    xneg.cpp
    xnot.cpp
    xnull.cpp
    xor.cpp
    xpow.cpp
    xrand.cpp
    xround.cpp
    xrowcol.cpp
    xsin.cpp
    xsqrt.cpp
    xsub.cpp
    xtan.cpp
    map.cpp
    xcoor.cpp
    xres.cpp
    terminal.cpp)
target_include_directories(grass-r-mapcalc PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
    "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(grass-r-mapcalc PRIVATE
    $<$<BOOL:${HAVE_SIGACTION}>:HAVE_SIGACTION>
    $<$<BOOL:${HAVE_DRAND48}>:HAVE_DRAND48>)
target_link_libraries(grass-r-mapcalc PRIVATE grass-gis grass-btree grass-rowio)
if(GRASS_BUILD_READLINE)
    find_package(unofficial-readline-win32 CONFIG QUIET)
    if(TARGET unofficial::readline-win32::readline)
        target_link_libraries(grass-r-mapcalc PRIVATE unofficial::readline-win32::readline)
    else()
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(Readline REQUIRED IMPORTED_TARGET readline)
        target_link_libraries(grass-r-mapcalc PRIVATE PkgConfig::Readline)
    endif()
    target_compile_definitions(grass-r-mapcalc PRIVATE HAVE_READLINE_READLINE_H)
endif()
set_target_properties(grass-r-mapcalc PROPERTIES
    OUTPUT_NAME r.mapcalc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-mapcalc "Raster")
