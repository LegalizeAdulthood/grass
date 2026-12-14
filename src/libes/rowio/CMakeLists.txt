add_library(grass-rowio STATIC
    fileno.cpp
    forget.cpp
    get.cpp
    put.cpp
    release.cpp
    setup.cpp)
target_include_directories(grass-rowio PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-rowio "Libraries")
