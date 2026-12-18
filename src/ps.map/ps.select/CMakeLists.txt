add_executable(grass-ps-select main.cpp devices.cpp list.cpp show.cpp select.cpp get.cpp)
target_link_libraries(grass-ps-select PRIVATE grass-gis)
set_target_properties(grass-ps-select PROPERTIES
    OUTPUT_NAME ps.select
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-ps-select "Print")
grass_install_commands(postscript grass-ps-select)
