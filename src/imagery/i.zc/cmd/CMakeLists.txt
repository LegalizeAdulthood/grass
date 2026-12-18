add_executable(grass-i-zc main.cpp findzc.cpp)
target_link_libraries(grass-i-zc PRIVATE grass-gis grass-gmath)
set_target_properties(grass-i-zc PROPERTIES
    OUTPUT_NAME i.zc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-zc "Imagery")
grass_install_commands(imagery-fourier grass-i-zc)
