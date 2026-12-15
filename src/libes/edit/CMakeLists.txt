add_library(grass-edit STATIC
    edit_cats.cpp
    edit_cellhd.cpp
    edit_hist.cpp)
target_include_directories(grass-edit PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-edit PRIVATE grass-gis grass-vask)
target_folder(grass-edit "Libraries")
