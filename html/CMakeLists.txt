install(DIRECTORY html/ DESTINATION documents/html COMPONENT help
    FILES_MATCHING PATTERN "*.html" PATTERN "*.gif" PATTERN "*.png" PATTERN "*.jpg")

# Overview pages refer to the html subdirectory in the source tree.
# The installed command reference puts both kinds of pages together.
file(GLOB overview_pages CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.html")
foreach(page IN LISTS overview_pages)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${page}")
    get_filename_component(name "${page}" NAME)
    file(READ "${page}" contents)
    string(REGEX REPLACE "([Hh][Rr][Ee][Ff]=\")[Hh][Tt][Mm][Ll]/" "\\1"
        contents "${contents}")
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${name}")
    file(CONFIGURE OUTPUT "${output}" CONTENT "${contents}" @ONLY)
    install(FILES "${output}" DESTINATION documents/html COMPONENT help)
endforeach()
install(FILES grassbutton.gif bullet_blue.gif DESTINATION documents/html COMPONENT help)

if(HAVE_UNISTD_H)
    find_package(Perl REQUIRED)
    file(STRINGS "${PROJECT_SOURCE_DIR}/src/CMD/VERSION" grass_version LIMIT_COUNT 1)
    set(converter "${PROJECT_SOURCE_DIR}/src/scripts/contrib/g.html2man/g.html2man")
    file(GLOB command_pages CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/html/*.html")
    set(man_pages)
    foreach(page IN LISTS command_pages)
        get_filename_component(name "${page}" NAME_WLE)
        set(output "${CMAKE_CURRENT_BINARY_DIR}/man1/${name}.1")
        add_custom_command(OUTPUT "${output}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/man1"
            COMMAND "${CMAKE_COMMAND}" -E env
                "GRASS_PERL=${PERL_EXECUTABLE}" "VERSION_NUMBER=${grass_version}"
                "${PERL_EXECUTABLE}" "${converter}" "${page}" "${output}" 1
            DEPENDS "${page}" "${converter}" "${PROJECT_SOURCE_DIR}/src/CMD/VERSION"
            VERBATIM)
        list(APPEND man_pages "${output}")
    endforeach()
    add_custom_target(grass-manual-pages ALL DEPENDS ${man_pages})
    target_folder(grass-manual-pages "Runtime data")
    install(FILES ${man_pages} DESTINATION man/man1 COMPONENT help)
endif()
