add_library(grass-ibtree STATIC
    create.cpp
    find.cpp
    free.cpp
    next.cpp
    rewind.cpp
    update.cpp)
target_include_directories(grass-ibtree PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-ibtree "Libraries")
