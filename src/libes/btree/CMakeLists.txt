add_library(grass-btree STATIC
    create.cpp
    find.cpp
    free.cpp
    next.cpp
    rewind.cpp
    update.cpp)
target_include_directories(grass-btree PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-btree "Libraries")
