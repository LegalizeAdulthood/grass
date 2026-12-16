add_library(grass-vector-control-points STATIC
    get_coor.cpp setup_trans.cpp print_trans.cpp)
target_link_libraries(grass-vector-control-points PUBLIC grass-vector-transform)
target_folder(grass-vector-control-points "Vector")

add_library(grass-vector-registration-form STATIC ask_trans.cpp creat_trans.cpp)
target_link_libraries(grass-vector-registration-form
    PRIVATE grass-vector-control-points grass-vask)
target_folder(grass-vector-registration-form "Vector")

add_library(grass-vector-control-transform STATIC transform_vector.cpp)
target_link_libraries(grass-vector-control-transform PRIVATE
    grass-vector-coordinate-output grass-vector-transform grass-vect32 grass-gis)
target_folder(grass-vector-control-transform "Vector")
