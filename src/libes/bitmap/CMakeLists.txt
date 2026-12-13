add_library(grass-bitmap STATIC
    bitmap.cpp
    sparse.cpp)
target_include_directories(grass-bitmap PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-bitmap PRIVATE grass-linkm)
target_folder(grass-bitmap "Libraries")
