add_executable(grass-r-random main.cpp count.cpp creat_rand.cpp random.cpp support.cpp)
target_link_libraries(grass-r-random PRIVATE grass-gis)
set_target_properties(grass-r-random PROPERTIES
    OUTPUT_NAME r.random
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-random "Raster")
