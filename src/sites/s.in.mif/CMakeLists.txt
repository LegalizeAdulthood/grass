add_library(grass-mif-points STATIC mif_points.cpp mif_attributes.cpp)
target_folder(grass-mif-points "Sites")

add_executable(grass-s-in-mif main.cpp)
target_link_libraries(grass-s-in-mif PRIVATE grass-mif-points grass-site-file grass-gis)
set_target_properties(grass-s-in-mif PROPERTIES
    OUTPUT_NAME s.in.mif
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-in-mif "Sites")
