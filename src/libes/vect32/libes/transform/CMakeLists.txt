add_library(grass-vector-transform STATIC inverse.cpp m_mult.cpp transform.cpp)
target_include_directories(grass-vector-transform PUBLIC
    "${PROJECT_SOURCE_DIR}/src/include" "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_folder(grass-vector-transform "Libraries")
