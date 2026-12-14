add_library(grass-lock STATIC
    lock.cpp
    unlock.cpp)
target_include_directories(grass-lock PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-lock "Libraries")
