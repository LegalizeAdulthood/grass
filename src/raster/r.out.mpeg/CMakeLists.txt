include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-out-mpeg main.cpp write.cpp)
target_include_directories(grass-r-out-mpeg PRIVATE "${PROJECT_BINARY_DIR}/include")
target_process_features(grass-r-out-mpeg)
target_link_libraries(grass-r-out-mpeg PRIVATE grass-gis)
set_target_properties(grass-r-out-mpeg PROPERTIES
    OUTPUT_NAME r.out.mpeg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-mpeg "Raster")
