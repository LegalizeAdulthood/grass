find_package(Freetype REQUIRED)
find_package(Iconv REQUIRED)

add_executable(grass-d-text-freetype main.cpp)
target_include_directories(grass-d-text-freetype PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-d-text-freetype PRIVATE
    grass-display grass-raster grass-gis Freetype::Freetype Iconv::Iconv)
set_target_properties(grass-d-text-freetype PROPERTIES
    OUTPUT_NAME d.text.freetype
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-text-freetype "Display")
grass_install_commands(display-freetype grass-d-text-freetype)
install(FILES freetypecap DESTINATION etc COMPONENT display-freetype)
