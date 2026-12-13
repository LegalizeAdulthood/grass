add_library(grass-linkm STATIC
    init.cpp
    new.cpp
    next.cpp
    oom.cpp
    dispose.cpp)
target_include_directories(grass-linkm PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-linkm "Libraries")
