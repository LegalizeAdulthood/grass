include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_library(grass-spline-sites-input STATIC spline_sites.cpp)
target_process_features(grass-spline-sites-input)
target_link_libraries(grass-spline-sites-input PRIVATE grass-gis)
add_dependencies(grass-spline-sites-input grass-s-o2n-tps)
target_folder(grass-spline-sites-input "Sites")

add_executable(grass-s-surf-rst main.cpp)
target_include_directories(grass-s-surf-rst PRIVATE "${PROJECT_SOURCE_DIR}/src/mapdev/v.surf.rst")
target_link_libraries(grass-s-surf-rst PRIVATE grass-spline-sites-input
    grass-site-file grass-spline-raster-scratch grass-rst-interp-float grass-rst-data grass-gis)
set_target_properties(grass-s-surf-rst PROPERTIES
    OUTPUT_NAME s.surf.rst
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-surf-rst "Sites")
