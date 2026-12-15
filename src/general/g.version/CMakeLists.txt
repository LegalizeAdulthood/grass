set(version_file "${PROJECT_SOURCE_DIR}/src/CMD/VERSION")
set(copyright_file "${PROJECT_SOURCE_DIR}/COPYING")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${version_file}" "${copyright_file}")

file(STRINGS "${version_file}" version_lines LIMIT_COUNT 3)
list(GET version_lines 0 VERSION_NUMBER)
list(GET version_lines 1 VERSION_DATE)
list(LENGTH version_lines version_line_count)
set(VERSION_UPDATE_PKG "")
if(version_line_count GREATER 2)
    list(GET version_lines 2 VERSION_UPDATE_PKG)
endif()

file(READ "${copyright_file}" GRASS_COPYING)
configure_file(version.h.in version.h @ONLY)

add_executable(grass-g-version main.cpp)
target_include_directories(grass-g-version PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(grass-g-version PRIVATE grass-gis)
set_target_properties(grass-g-version PROPERTIES
    OUTPUT_NAME g.version
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-version "General")
