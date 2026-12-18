add_executable(grass-s-univar main.cpp univar.cpp)
target_link_libraries(grass-s-univar PRIVATE grass-gis)
set_target_properties(grass-s-univar PROPERTIES
    OUTPUT_NAME s.univar
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-univar "Sites")

grass_install_commands(sites-raster grass-s-univar)
