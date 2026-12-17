add_library(grass-painter-selection STATIC painter_selection.cpp)
target_link_libraries(grass-painter-selection PUBLIC grass-gis)
target_include_directories(grass-painter-selection PUBLIC .)
target_folder(grass-painter-selection "Paint")

add_subdirectory(cmd)
add_subdirectory(inter)
