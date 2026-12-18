add_library(grass-image STATIC image.cpp)
target_include_directories(grass-image
    PRIVATE "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-image "Libraries")
