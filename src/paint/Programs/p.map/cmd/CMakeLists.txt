add_executable(grass-paint-pattern-compiler patcc.cpp)
set_target_properties(grass-paint-pattern-compiler PROPERTIES
    OUTPUT_NAME patcc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/paint$<0:>")
target_folder(grass-paint-pattern-compiler "Paint")

set(paint_asset_directory "${PROJECT_BINARY_DIR}/etc/paint")
add_custom_command(
    OUTPUT "${paint_asset_directory}/patterns" "${paint_asset_directory}/patterns.index" "${paint_asset_directory}/header"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${paint_asset_directory}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/PATTERNS" "${paint_asset_directory}/patterns"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/HEADER" "${paint_asset_directory}/header"
    COMMAND grass-paint-pattern-compiler "${paint_asset_directory}/patterns"
    DEPENDS grass-paint-pattern-compiler PATTERNS HEADER
    VERBATIM)
add_custom_target(grass-paint-map-assets ALL DEPENDS
    "${paint_asset_directory}/patterns" "${paint_asset_directory}/patterns.index" "${paint_asset_directory}/header")
target_folder(grass-paint-map-assets "Paint")

if(TARGET grass-paint-applib)
    add_library(grass-p-map-patterns OBJECT
        alloc_pats.cpp builtin.cpp cat_color.cpp color.cpp ctable.cpp line_style.cpp
        lookup.cpp patcolor.cpp pattern.cpp predef_pat.cpp set_pat.cpp scan_color.cpp)
    target_link_libraries(grass-p-map-patterns PRIVATE grass-paint-applib grass-gis)
    add_dependencies(grass-p-map-patterns grass-paint-map-assets)
    target_folder(grass-p-map-patterns "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-p-map-parser OBJECT
        case.cpp cellfile.cpp chk_scale.cpp comment.cpp error.cpp input.cpp input_pat.cpp
        key_data.cpp label.cpp lblfile.cpp outline.cpp parse_list.cpp plfile.cpp scan_gis.cpp
        scan_misc.cpp scan_ref.cpp session.cpp sitefile.cpp title.cpp vectfile.cpp
        vectr_info.cpp windfile.cpp yesno.cpp)
    target_link_libraries(grass-p-map-parser PRIVATE
        grass-paint-applib grass-vect32 grass-gis grass-icon)
    target_include_directories(grass-p-map-parser PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis"
        "${PROJECT_BINARY_DIR}/include")
    target_folder(grass-p-map-parser "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-paint-font-reader STATIC font.cpp)
    target_link_libraries(grass-paint-font-reader PRIVATE grass-gis)
    add_dependencies(grass-paint-font-reader grass-stroke-fonts)
    target_folder(grass-paint-font-reader "Paint")

    add_library(grass-p-map-renderer OBJECT
        cont_move.cpp diamond.cpp distance.cpp vectdraw.cpp vectdot.cpp
        do_grid.cpp do_labels.cpp do_plfile.cpp do_sites.cpp do_vectors.cpp dot.cpp
        draw_icon.cpp draw_line.cpp draw_text.cpp getcats.cpp getgrid.cpp
        graph_line.cpp graph_pnt.cpp graph_text.cpp header.cpp line_eq.cpp map.cpp
        mask_vctrs.cpp scale.cpp set_color.cpp set_grphcs.cpp set_width.cpp trailer.cpp)
    target_link_libraries(grass-p-map-renderer PRIVATE
        grass-paint-applib grass-vect32 grass-gis grass-dlg grass-icon)
    add_dependencies(grass-p-map-renderer grass-stroke-fonts)
    target_folder(grass-p-map-renderer "Paint")
endif()

if(TARGET grass-paint-applib)
    add_executable(grass-p-map main.cpp)
    target_link_libraries(grass-p-map PRIVATE
        grass-p-map-patterns grass-p-map-parser grass-p-map-renderer
        grass-paint-applib grass-paint-font-reader grass-vect32 grass-dlg grass-icon grass-gis grass-datetime)
    target_include_directories(grass-p-map PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
    add_dependencies(grass-p-map grass-paint-map-assets grass-stroke-fonts)
    set_target_properties(grass-p-map PROPERTIES
        OUTPUT_NAME p.map
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-p-map "Paint")
    grass_install_commands(print-tools grass-p-map)
endif()

install(FILES "${paint_asset_directory}/header"
    "${paint_asset_directory}/patterns" "${paint_asset_directory}/patterns.index"
    DESTINATION etc/paint COMPONENT print-tools)
