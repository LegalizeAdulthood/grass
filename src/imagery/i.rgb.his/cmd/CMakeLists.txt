add_executable(grass-i-rgb-his r2hmain.cpp rgb2his.cpp openfiles.cpp closefiles.cpp)
add_executable(grass-i-his-rgb h2rmain.cpp his2rgb.cpp openfiles.cpp closefiles.cpp)
target_link_libraries(grass-i-rgb-his PRIVATE grass-gis)
target_link_libraries(grass-i-his-rgb PRIVATE grass-gis)
set_target_properties(grass-i-rgb-his PROPERTIES
    OUTPUT_NAME i.rgb.his
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
set_target_properties(grass-i-his-rgb PROPERTIES
    OUTPUT_NAME i.his.rgb
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-rgb-his "Imagery")
target_folder(grass-i-his-rgb "Imagery")
