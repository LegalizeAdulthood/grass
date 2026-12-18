find_program(GRASS_MSGFMT NAMES msgfmt
    HINTS
        "${VCPKG_INSTALLED_DIR}/${VCPKG_HOST_TRIPLET}/tools/gettext/bin"
        "${VCPKG_INSTALLED_DIR}/${VCPKG_HOST_TRIPLET}/tools/gettext"
    NO_CMAKE_FIND_ROOT_PATH
    REQUIRED)

file(GLOB catalogs CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "*/LC_MESSAGES/*.po")
set(message_catalogs)
foreach(catalog IN LISTS catalogs)
    get_filename_component(directory "${catalog}" DIRECTORY)
    get_filename_component(domain "${catalog}" NAME_WLE)
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${directory}/${domain}.mo")
    set(compiler "${CMAKE_CURRENT_SOURCE_DIR}/CompileCatalog.cmake")
    add_custom_command(OUTPUT "${output}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${directory}"
        COMMAND "${CMAKE_COMMAND}"
            "-Dinput=${CMAKE_CURRENT_SOURCE_DIR}/${catalog}"
            "-Doutput=${output}"
            "-Dmsgfmt=${GRASS_MSGFMT}"
            -P "${compiler}"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${catalog}" "${compiler}"
        VERBATIM)
    list(APPEND message_catalogs "${output}")
    install(FILES "${output}" DESTINATION "locale/${directory}" COMPONENT translations)
endforeach()
add_custom_target(grass-message-catalogs ALL DEPENDS ${message_catalogs})
target_folder(grass-message-catalogs "Runtime data")
