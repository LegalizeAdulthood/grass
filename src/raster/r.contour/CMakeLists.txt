include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-contour main.cpp cont.cpp line_cent.cpp)
target_process_features(grass-r-contour)
target_link_libraries(grass-r-contour PRIVATE grass-gis grass-vect32 grass-dig-atts)
set_target_properties(grass-r-contour PROPERTIES
    OUTPUT_NAME r.contour
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-contour "Raster")
