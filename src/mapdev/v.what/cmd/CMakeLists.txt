add_executable(grass-v-what main.cpp what.cpp)
target_include_directories(grass-v-what PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-v-what PRIVATE grass-vect32 grass-gis)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    target_compile_definitions(grass-v-what PRIVATE HAVE_MONITOR_POINTER)
    target_link_libraries(grass-v-what PRIVATE grass-display grass-raster)
endif()
set_target_properties(grass-v-what PROPERTIES
    OUTPUT_NAME v.what
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-what "Vector")
