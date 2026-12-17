add_library(grass-ortho-matrix STATIC
    error.cpp isnull.cpp m_add.cpp m_copy.cpp m_inverse.cpp m_mult.cpp
    m_transpose.cpp m_zero.cpp)
target_include_directories(grass-ortho-matrix PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-ortho-matrix "Imagery")
