add_executable(grass-m-sdts-read m.sdts.read.cpp)
target_link_libraries(grass-m-sdts-read PRIVATE grass-fips123 grass-gis)
target_include_directories(grass-m-sdts-read PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-m-sdts-read PROPERTIES
    OUTPUT_NAME m.sdts.read
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-sdts-read "Contributed")

grass_install_commands(contributed-sdts grass-m-sdts-read)
