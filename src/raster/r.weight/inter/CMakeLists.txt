find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

bison_target(WeightParser gis_pars.y
    "${CMAKE_CURRENT_BINARY_DIR}/y.tab.cpp"
    DEFINES_FILE "${CMAKE_CURRENT_BINARY_DIR}/y.tab.h")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/gis_lxcl.l"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/gis_lxcl.l" NEWLINE_STYLE UNIX)
flex_target(WeightScanner "${CMAKE_CURRENT_BINARY_DIR}/gis_lxcl.l"
    "${CMAKE_CURRENT_BINARY_DIR}/lex.yy.cpp")
add_flex_bison_dependency(WeightScanner WeightParser)

add_executable(grass-r-weight
    ${BISON_WeightParser_OUTPUTS}
    ${FLEX_WeightScanner_OUTPUTS}
    add_mult.cpp
    ask_weight.cpp
    assign.cpp
    colors.cpp
    choose_map.cpp
    execute.cpp
    dots.cpp
    falloc.cpp
    gets.cpp
    getc.cpp
    histo.cpp
    list_anal.cpp
    list_cats.cpp
    list_maps.cpp
    sav_rec.cpp
    weighted.cpp
    set_sigs.cpp
    write_supp.cpp
)
target_include_directories(grass-r-weight PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-weight PRIVATE
    grass-d grass-display grass-raster grass-edit grass-vask grass-gis)
set_target_properties(grass-r-weight PROPERTIES
    OUTPUT_NAME r.weight
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc")
target_folder(grass-r-weight "Raster")

file(GENERATE OUTPUT "${PROJECT_BINARY_DIR}/inter/r.weight"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/weight.sh" NEWLINE_STYLE UNIX
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                     GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
file(COPY HELP_TEXT/ DESTINATION "${PROJECT_BINARY_DIR}/txt/WEIGHT")

grass_install_runtime(etc raster-weight grass-r-weight)
grass_install_frontends(raster-weight r.weight)
install(PROGRAMS "${PROJECT_BINARY_DIR}/inter/r.weight"
    DESTINATION etc/bin/inter COMPONENT raster-weight)
install(DIRECTORY HELP_TEXT/ DESTINATION txt/WEIGHT COMPONENT raster-weight)
