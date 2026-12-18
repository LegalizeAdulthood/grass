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

add_library(grass-mapcalc-common OBJECT
    ${BISON_MapcalcParser_OUTPUTS}
    ${FLEX_MapcalcScanner_OUTPUTS}
    evaluate.cpp
    expression.cpp
    function.cpp
    check.cpp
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
    terminal.cpp)

add_executable(grass-r-mapcalc
    main.cpp
    map.cpp
    xcoor.cpp
    xres.cpp)
target_link_libraries(grass-r-mapcalc PRIVATE grass-mapcalc-common grass-rowio)

add_executable(grass-r3-mapcalc
    main.cpp
    map3.cpp
    xcoor3.cpp
    xres3.cpp)
target_compile_definitions(grass-r3-mapcalc PRIVATE GRASS_MAPCALC_VOLUME)
target_link_libraries(grass-r3-mapcalc PRIVATE grass-mapcalc-common grass-g3d)

if(GRASS_BUILD_READLINE)
    find_package(unofficial-readline-win32 CONFIG QUIET)
    if(TARGET unofficial::readline-win32::readline)
        set(mapcalc_readline unofficial::readline-win32::readline)
    else()
        find_path(Readline_INCLUDE_DIR NAMES readline/readline.h REQUIRED)
        find_library(Readline_LIBRARY NAMES readline REQUIRED)
        set(CURSES_NEED_NCURSES TRUE)
        set(CURSES_NEED_WIDE TRUE)
        find_package(Curses REQUIRED)

        add_library(grass-mapcalc-readline INTERFACE)
        target_include_directories(grass-mapcalc-readline SYSTEM INTERFACE
            "${Readline_INCLUDE_DIR}" ${CURSES_INCLUDE_DIRS})
        target_link_libraries(grass-mapcalc-readline INTERFACE
            "${Readline_LIBRARY}" ${CURSES_LIBRARIES})
        set(mapcalc_readline grass-mapcalc-readline)
    endif()
endif()

target_include_directories(grass-mapcalc-common PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
    "${PROJECT_BINARY_DIR}/include")
target_compile_definitions(grass-mapcalc-common PRIVATE
    $<$<BOOL:${HAVE_DRAND48}>:HAVE_DRAND48>)
target_link_libraries(grass-mapcalc-common PRIVATE grass-gis grass-btree)
if(GRASS_BUILD_READLINE)
    target_link_libraries(grass-mapcalc-common PRIVATE "${mapcalc_readline}")
    target_compile_definitions(grass-mapcalc-common PRIVATE HAVE_READLINE_READLINE_H)
endif()
target_folder(grass-mapcalc-common "Raster")

foreach(command IN ITEMS r-mapcalc r3-mapcalc)
    set(target "grass-${command}")
    target_include_directories("${target}" PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
        "${PROJECT_BINARY_DIR}/include")
    target_compile_definitions("${target}" PRIVATE
        $<$<BOOL:${HAVE_SIGACTION}>:HAVE_SIGACTION>)
    target_link_libraries("${target}" PRIVATE grass-gis grass-btree)
    if(GRASS_BUILD_READLINE)
        target_link_libraries("${target}" PRIVATE "${mapcalc_readline}")
    endif()
    string(REPLACE "-" "." command_name "${command}")
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "${command_name}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder("${target}" "Raster")
endforeach()

grass_install_commands(raster-mapcalc grass-r-mapcalc grass-r3-mapcalc)
