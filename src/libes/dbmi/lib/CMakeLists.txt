add_library(grass-dbmi STATIC
    alloc.cpp
    error.cpp
    string.cpp
    zero.cpp)
target_include_directories(grass-dbmi
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-dbmi "Libraries")
