configure_file("${CMAKE_CURRENT_SOURCE_DIR}/prolog.ps"
               "${PROJECT_BINARY_DIR}/etc/paint/prolog.ps" COPYONLY)

add_library(grass-ps-map-printer OBJECT read_cfg.cpp makeprocs.cpp ps_header.cpp)
target_link_libraries(grass-ps-map-printer PRIVATE grass-gis)
target_folder(grass-ps-map-printer "Print")

add_library(grass-ps-map-parser OBJECT
    cellfile.cpp chk_scale.cpp comment.cpp ctablfile.cpp error.cpp groupfile.cpp hdrfile.cpp
    infofile.cpp input.cpp key_data.cpp label.cpp lblfile.cpp map_info.cpp outl_io.cpp
    parse_list.cpp plfile.cpp rgbfile.cpp scan_gis.cpp scan_misc.cpp scan_ref.cpp session.cpp
    sitefile.cpp vectfile.cpp vlegfile.cpp windfile.cpp yesno.cpp)
target_link_libraries(grass-ps-map-parser PRIVATE
    grass-vect32 grass-imagery grass-dig-atts grass-gis grass-gmath)
target_include_directories(grass-ps-map-parser PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
target_folder(grass-ps-map-parser "Print")

add_library(grass-ps-map-raster OBJECT
    do_masking.cpp ps_clrtbl.cpp ps_fclrtbl.cpp ps_colors.cpp
    ps_outline.cpp rast_plot.cpp map_setup.cpp scale.cpp)
target_link_libraries(grass-ps-map-raster PRIVATE grass-gis)
target_folder(grass-ps-map-raster "Print")

add_library(grass-ps-map-page OBJECT box_stuff.cpp distance.cpp do_header.cpp fit_map.cpp get_font.cpp gprims.cpp mtextbox.cpp textbox.cpp)
target_link_libraries(grass-ps-map-page PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-ps-map-page "Print")

add_library(grass-ps-map-overlays OBJECT do_grid.cpp do_labels.cpp do_plfile.cpp do_psfiles.cpp do_sites.cpp eps.cpp getgrid.cpp)
target_link_libraries(grass-ps-map-overlays PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-ps-map-overlays "Print")

add_library(grass-ps-map-vectors OBJECT do_vectors.cpp ps_area.cpp ps_vector.cpp vect.cpp vlegend.cpp)
target_link_libraries(grass-ps-map-vectors PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-ps-map-vectors "Print")

add_executable(grass-ps-map main.cpp ps_map.cpp)
target_link_libraries(grass-ps-map PRIVATE
    grass-ps-map-printer grass-ps-map-parser grass-ps-map-raster
    grass-ps-map-page grass-ps-map-overlays grass-ps-map-vectors
    grass-vect32 grass-imagery grass-dig-atts grass-gis grass-gmath)
target_include_directories(grass-ps-map PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-ps-map PROPERTIES
    OUTPUT_NAME ps.map
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-ps-map "Print")

install(TARGETS grass-ps-map RUNTIME DESTINATION cmd COMPONENT postscript)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/prolog.ps"
    DESTINATION etc/paint COMPONENT postscript)
