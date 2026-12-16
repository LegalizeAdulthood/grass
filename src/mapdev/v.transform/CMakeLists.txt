add_library(grass-vector-control-points STATIC
    get_coor.cpp setup_trans.cpp print_trans.cpp)
target_link_libraries(grass-vector-control-points PUBLIC grass-vector-transform)
target_folder(grass-vector-control-points "Vector")
