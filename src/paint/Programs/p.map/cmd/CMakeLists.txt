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
