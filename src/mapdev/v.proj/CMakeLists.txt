add_library(grass-vector-projection STATIC setenv.cpp vector_projection.cpp)
target_include_directories(grass-vector-projection PUBLIC "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-vector-projection PUBLIC grass-proj PRIVATE grass-gis)
target_folder(grass-vector-projection "Vector")
