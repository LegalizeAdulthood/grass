add_library(grass-geographic-quads STATIC calc_quads.cpp convert.cpp)
target_include_directories(grass-geographic-quads PUBLIC "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-geographic-quads PUBLIC grass-proj PRIVATE grass-gis)
target_folder(grass-geographic-quads "Vector")
