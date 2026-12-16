add_library(grass-contour-chain STATIC label_lines.cpp line_center.cpp)
target_link_libraries(grass-contour-chain PRIVATE grass-vect32)
target_folder(grass-contour-chain "Vector")
