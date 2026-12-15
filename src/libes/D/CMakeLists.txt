add_library(grass-d STATIC
    Dcell.cpp
    Dchoose.cpp
    Dclear.cpp
    Derase.cpp
    Dnew.cpp
    Dremove.cpp
    Dscreen.cpp)
target_include_directories(grass-d PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-d PRIVATE grass-display grass-raster grass-gis)
target_folder(grass-d "Libraries")
