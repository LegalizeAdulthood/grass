add_executable(grass-g-gisenv main.cpp)
target_include_directories(grass-g-gisenv PRIVATE "${PROJECT_BINARY_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/../private")
target_link_libraries(grass-g-gisenv PRIVATE grass-gis)
set_target_properties(grass-g-gisenv PROPERTIES
    OUTPUT_NAME g.gisenv
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-gisenv "General")

grass_install_commands(session-tools grass-g-gisenv)
