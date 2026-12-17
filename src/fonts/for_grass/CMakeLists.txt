add_executable(grass-stroke-font-generator stage_fonts.cpp)
target_folder(grass-stroke-font-generator "Fonts")

set(font_sources "${CMAKE_CURRENT_SOURCE_DIR}/../fonts")
set(font_destination "${PROJECT_BINARY_DIR}/fonts")
set(font_names
    cyrilc gothgbt gothgrt gothitt greekc greekcs greekp greeks
    italicc italiccs italict romanc romancs romand romans romant scriptc scripts)
set(font_maps)
set(font_files)
foreach(font IN LISTS font_names)
    list(APPEND font_maps "${font_sources}/${font}.hmp")
    list(APPEND font_files "${font_destination}/${font}")
endforeach()
add_custom_command(
    OUTPUT ${font_files}
    COMMAND grass-stroke-font-generator "${font_sources}" "${font_destination}" ${font_maps}
    DEPENDS grass-stroke-font-generator ${font_maps}
        "${font_sources}/hersh.oc1" "${font_sources}/hersh.oc2"
        "${font_sources}/hersh.oc3" "${font_sources}/hersh.oc4"
    VERBATIM)
add_custom_target(grass-stroke-fonts ALL DEPENDS ${font_files})
target_folder(grass-stroke-fonts "Fonts")

if(USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES)
    foreach(font IN ITEMS cyrilc greekc greekcs greekp greeks)
        install(FILES "${font_destination}/${font}" DESTINATION fonts COMPONENT gks-monitor)
    endforeach()
endif()
