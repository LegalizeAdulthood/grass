add_library(grass-rst-interp-float STATIC
    func2d.cpp
    input2d.cpp
    vinput2d.cpp
    interp2d.cpp
    output2d.cpp
    point2d.cpp
    secpar2d.cpp
    segmen2d.cpp
    write2d.cpp
    matrix.cpp
    minmax.cpp
    init2d.cpp
    ressegm2d.cpp
    resout2d.cpp)
target_include_directories(grass-rst-interp-float PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-rst-interp-float PUBLIC grass-rst-tree grass-gis grass-gmath grass-bitmap grass-linkm grass-vect32)
target_folder(grass-rst-interp-float "Libraries")
