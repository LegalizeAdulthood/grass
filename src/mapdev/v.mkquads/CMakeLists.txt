add_library(grass-geographic-quads STATIC calc_quads.cpp convert.cpp)
target_include_directories(grass-geographic-quads PUBLIC "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-geographic-quads PUBLIC grass-proj PRIVATE grass-gis)
target_folder(grass-geographic-quads "Vector")

add_library(grass-quadrangle-geometry STATIC write_quads.cpp)
target_link_libraries(grass-quadrangle-geometry
    PUBLIC grass-geographic-quads
    PRIVATE grass-vect32 grass-gis)
target_folder(grass-quadrangle-geometry "Vector")

add_library(grass-quadrangle-outputs STATIC quad_points.cpp wind_quads.cpp)
target_link_libraries(grass-quadrangle-outputs PUBLIC grass-geographic-quads PRIVATE grass-gis)
target_folder(grass-quadrangle-outputs "Vector")
