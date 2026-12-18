find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

bison_target(CombineParser gis_pars.y
    "${CMAKE_CURRENT_BINARY_DIR}/y.tab.cpp"
    DEFINES_FILE "${CMAKE_CURRENT_BINARY_DIR}/y.tab.h")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/gis_lxcl.l"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/gis_lxcl.l" NEWLINE_STYLE UNIX)
flex_target(CombineScanner "${CMAKE_CURRENT_BINARY_DIR}/gis_lxcl.l"
    "${CMAKE_CURRENT_BINARY_DIR}/lex.yy.cpp")
add_flex_bison_dependency(CombineScanner CombineParser)

add_executable(grass-r-combine
    ${BISON_CombineParser_OUTPUTS}
    ${FLEX_CombineScanner_OUTPUTS}
    main.cpp
    colors.cpp
    cover_num.cpp
    cry_n_die.cpp
    eval_tree.cpp
    falloc.cpp
    getc.cpp
    get_cats.cpp
    get_c_win.cpp
    get_win.cpp
    group.cpp
    init_comb.cpp
    r_alc_lbuf.cpp
    r_cls_cell.cpp
    r_find_val.cpp
    r_fre_lbuf.cpp
    r_opn_cell.cpp
    r_pr_hist.cpp
    r_rd_line.cpp
    r_sum_tree.cpp
    r_wr_line.cpp
    r_wr_supp.cpp
    set_sigs.cpp
    sigint.cpp
    write.cpp
)
target_include_directories(grass-r-combine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-combine PRIVATE grass-d grass-display grass-raster grass-gis)
set_target_properties(grass-r-combine PROPERTIES
    OUTPUT_NAME r.combine
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc")
target_folder(grass-r-combine "Raster")

file(GENERATE OUTPUT "${PROJECT_BINARY_DIR}/scripts/r.combine"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/combine.sh" NEWLINE_STYLE UNIX
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                     GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
file(COPY HELP_TEXT/ DESTINATION "${PROJECT_BINARY_DIR}/txt/COMBINE")

grass_install_runtime(etc raster-combine grass-r-combine)
install(PROGRAMS "${PROJECT_BINARY_DIR}/scripts/r.combine"
    DESTINATION scripts COMPONENT raster-combine)
install(DIRECTORY HELP_TEXT/ DESTINATION txt/COMBINE COMPONENT raster-combine)
