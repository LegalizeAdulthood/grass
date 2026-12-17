set(copyright_file "${PROJECT_SOURCE_DIR}/COPYING")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${copyright_file}")

file(READ "${copyright_file}" GRASS_COPYING)
configure_file(copyright.h.in copyright.h @ONLY)

add_executable(grass-g-version main.cpp)
target_include_directories(grass-g-version PRIVATE
    "${PROJECT_BINARY_DIR}/include" "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(grass-g-version PRIVATE grass-gis)
set_target_properties(grass-g-version PROPERTIES
    OUTPUT_NAME g.version
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-version "General")

install(TARGETS grass-g-version RUNTIME DESTINATION cmd COMPONENT gis-core)
