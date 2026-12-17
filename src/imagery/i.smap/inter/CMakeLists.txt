include("${PROJECT_SOURCE_DIR}/src/imagery/private/ImageryFrontend.cmake")
add_executable(grass-i-smap-inter main.cpp)
set_target_properties(grass-i-smap-inter PROPERTIES OUTPUT_NAME i.smap)
target_imagery_frontend(grass-i-smap-inter grass-i-smap)
