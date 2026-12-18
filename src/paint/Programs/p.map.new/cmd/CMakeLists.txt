if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-parser OBJECT
        case.cpp cellfile.cpp chk_scale.cpp comment.cpp error.cpp input.cpp input_pat.cpp
        key_data.cpp label.cpp lblfile.cpp outline.cpp parse_list.cpp plfile.cpp scan_gis.cpp
        scan_misc.cpp scan_ref.cpp session.cpp sitefile.cpp title.cpp vectfile.cpp
        vectr_info.cpp windfile.cpp yesno.cpp regionfile.cpp linefile.cpp
        getrast.cpp getvect.cpp getsite.cpp getdata.cpp getd.cpp getpat.cpp)
    target_link_libraries(grass-p-map-new-parser PRIVATE
        grass-paint-applib grass-vect32 grass-gis grass-icon)
    target_include_directories(grass-p-map-new-parser PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
    target_folder(grass-p-map-new-parser "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-renderer OBJECT
        alloc_pats.cpp builtin.cpp cat_color.cpp color.cpp cont_move.cpp ctable.cpp diamond.cpp
        distance.cpp vectdraw.cpp vectdot.cpp do_labels.cpp do_plfile.cpp do_sites.cpp
        do_vectors.cpp dot.cpp draw_icon.cpp draw_line.cpp draw_text.cpp getcats.cpp getgrid.cpp
        graph_line.cpp graph_pnt.cpp graph_text.cpp header.cpp line_eq.cpp line_style.cpp
        lookup.cpp map10.cpp mask_vctrs.cpp pattern.cpp predef_pat.cpp patcolor.cpp scale.cpp
        scan_color.cpp set_color.cpp set_grphcs.cpp set_pat.cpp set_width.cpp trailer.cpp)
    target_link_libraries(grass-p-map-new-renderer PRIVATE
        grass-paint-applib grass-stroke-font-reader grass-vect32 grass-dlg grass-icon grass-gis)
    add_dependencies(grass-p-map-new-renderer grass-paint-map-assets grass-stroke-fonts)
    target_folder(grass-p-map-new-renderer "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-legend OBJECT do_cat.cpp do_legend.cpp get_catcolor.cpp draw_cat.cpp set_diffus.cpp pre_legend.cpp vdrawb.cpp legendtable.cpp do_ramp.cpp draw_ramp.cpp)
    target_link_libraries(grass-p-map-new-legend PRIVATE
        grass-paint-applib grass-stroke-font-reader grass-vect32 grass-dlg grass-icon grass-gis)
    target_folder(grass-p-map-new-legend "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-scalebar OBJECT barscale.cpp do_barscale.cpp draw_bar.cpp redraw_bar.cpp)
    target_link_libraries(grass-p-map-new-scalebar PRIVATE
        grass-paint-applib grass-stroke-font-reader grass-vect32 grass-dlg grass-icon grass-gis)
    target_folder(grass-p-map-new-scalebar "Paint")
endif()

if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-region OBJECT rotatebox.cpp dobackground.cpp mask_grid.cpp do_newgrid.cpp griddraw.cpp do_region.cpp drwline.cpp)
    target_link_libraries(grass-p-map-new-region PRIVATE
        grass-paint-applib grass-stroke-font-reader grass-vect32 grass-dlg grass-icon grass-gis)
    target_folder(grass-p-map-new-region "Paint")
endif()

if(TARGET grass-paint-applib)
    add_executable(grass-p-map-new main.cpp)
    target_link_libraries(grass-p-map-new PRIVATE
        grass-p-map-new-parser grass-p-map-new-renderer grass-p-map-new-legend
        grass-p-map-new-scalebar grass-p-map-new-region
        grass-paint-applib grass-stroke-font-reader grass-vect32 grass-dlg grass-icon
        grass-gis grass-datetime)
    target_include_directories(grass-p-map-new PRIVATE
        "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
    add_dependencies(grass-p-map-new grass-paint-map-assets grass-stroke-fonts)
    set_target_properties(grass-p-map-new PROPERTIES
        OUTPUT_NAME p.map.new
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-p-map-new "Paint")
    grass_install_commands(print-tools grass-p-map-new)
endif()
