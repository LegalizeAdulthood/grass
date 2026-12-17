add_library(grass-imagery-class-statistics STATIC
    statistics.cpp band_files.cpp readbands.cpp)
target_link_libraries(grass-imagery-class-statistics PRIVATE
    grass-imagery grass-gis grass-vask)
target_folder(grass-imagery-class-statistics "Imagery")

add_executable(grass-i-class
    main.cpp add_point.cpp analyze_sig.cpp ask_files.cpp cellhd.cpp
    complete_reg.cpp conv.cpp curses.cpp define_reg.cpp del_point.cpp
    draw_reg.cpp draw_cell.cpp driver.cpp edge.cpp edge_order.cpp
    edge_point.cpp erase_reg.cpp g_init.cpp graphics.cpp histograms.cpp
    init_reg.cpp input.cpp input_color.cpp input_std.cpp mouse.cpp
    outline.cpp redisplay.cpp remove_mask.cpp restore_reg.cpp save_reg.cpp
    set_signals.cpp sigint.cpp signature.cpp title.cpp view.cpp
    zoom_box.cpp)
target_link_libraries(grass-i-class PRIVATE
    grass-imagery-class-statistics grass-imagery grass-d grass-display
    grass-raster grass-gis grass-vask grass-gmath)
set_target_properties(grass-i-class PROPERTIES
    OUTPUT_NAME i.class
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-class "Imagery")
